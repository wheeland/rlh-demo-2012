#ifndef __TERRAIN_LIB_CHUNKDB_H__
#define __TERRAIN_LIB_CHUNKDB_H__


#include "TerrainLib/Chunk.h"
#include "RlhUtil/threadpool.h"

#include <SDL/SDL.h>
#include <vector>


namespace Terrain {


/**
 * Database to asynchroniously generate chunk data on behalf of renderers.
 * Builds jobs, which use the associated Generator object to build the chunks.
 * The jobs get executed by worker threads owned by this ChunkDB.
 */
template <class ChunkType> 
class ChunkDB {
	public:
		/**
		 * Callback to generate chunks
		 */
		struct Generator
		{
			virtual ChunkType *create(const ChunkKey &key) const = 0;
		};
		
		// levelStep > 1: only give out chunks every X levels.
		// e.g. for level 0,2,4...
		ChunkDB(const Generator *gen, int levelStep = 1)
			: generator(gen), _levelStep(levelStep)
		{
			threadPool = new RlhUtil::ThreadPool(1);
		}
			
		~ChunkDB() {
			clearChunkMap(active);
			clearChunkMap(cached);
			
			threadPool->stop();
		}
		
		ChunkType *request(ChunkKey key, bool instant = true) {
			while (key.level() % _levelStep != 0) {
				key = key.parentKey();
			}
			
			// search active chunks first
			if (active.count(key))
				return active[key];
			
			// if its in the cached chunks map, move it to the active chunks map
			if (cached.count(key)) {
				ChunkType *result = (active[key] = cached[key]);
				cached.erase(key);
				return result;
			}
			
			// compute insantly and return it?
			if (instant)
				return (active[key] = generator->create(key));
			
			// if a job for the requested Chunk has already been issued, exit
			if (activeJobs.count(key))
				return NULL;
	
			// issue new job, insert into job list
			threadPool->submit( (activeJobs[key] = new ChunkJob(this, key)) );

			return NULL;
		}
		
		void release(ChunkType *chunk) {
			if (chunk->refCount() <= 0 && active.count(*chunk)) {
				active.erase(*chunk);
				cached[*chunk] = chunk;
			}
		}
		
		void trim(int maxCachedSize) {
		}
		
		void finishJobs() {
			threadPool->finishJobs();
		}
		
	private:
		const Generator *generator;
		int _levelStep;
		
		ChunkMap<ChunkType*> active;
		ChunkMap<ChunkType*> cached;
		
		RlhUtil::ThreadPool *threadPool;
		
		// clear a map of chunks and delete all chunks therein
		void clearChunkMap(ChunkMap<ChunkType*> &map) {
			for (typename ChunkMap<ChunkType*>::iterator it = map.begin(); it != map.end(); ++it) {
				delete it->second;
			}
			map.clear();
		}
		
		// job to generate Chunk
		class ChunkJob : public RlhUtil::Job {
			protected:
				ChunkDB *chunkDB;
				ChunkKey key;
				ChunkType *generatedChunk;
			public:
				ChunkJob(ChunkDB *cdb, const ChunkKey &k)
					: chunkDB(cdb), key(k), generatedChunk(NULL) {};
					
				virtual void run() {
					generatedChunk = chunkDB->generator->create(key);
				};
				
				virtual void done() {
					// has another thread been here before?
					if (chunkDB->cached.count(key) || chunkDB->active.count(key)) {
							delete generatedChunk;
					} else {
						chunkDB->cached[key] = generatedChunk;
					}
					chunkDB->activeJobs.erase(key);
				};
		};
		
		friend class ChunkJob;
		ChunkMap<ChunkJob*> activeJobs;
};

};


#endif /* __TERRAIN_LIB_CHUNKDB_H__ */

