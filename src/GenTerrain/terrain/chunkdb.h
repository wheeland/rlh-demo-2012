#ifndef __CHUNKDB_H__
#define __CHUNKDB_H__


namespace Terrain {
	template <class ChunkType> class ChunkDB;
	class Terrain;
};


#include "chunk.h"
#include "terrain.h"
#include "RlhUtil/job.h"
#include <SDL/SDL.h>


namespace Terrain {


// Database to asynchroniously generate chunk data on behalf of renderers.
// Builds jobs, which use the associated Terrain object to build the chunks.
// The jobs get executed by external worker threads.
template <class ChunkType> 
class ChunkDB {
	public:
		typedef ChunkType* (*Generator)(const Terrain*,const ChunkKey&);
		
		// levelStep > 1: only give out chunks every X levels.
		// e.g. for level 0,2,4...
		ChunkDB(const Terrain *t, Generator gen, RlhUtil::JobQueue *jq, int levelStep = 1)
			: terrain(t), generateChunk(gen), jobQueue(jq), _levelStep(levelStep) {
		};
			
		~ChunkDB() {
			clearChunkMap(active);
			clearChunkMap(cached);
		};
		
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
				return (active[key] = generateChunk(terrain, key));
			
			// if a job for the requested Chunk has already been issued, exit
			if (activeJobs.count(key))
				return NULL;
	
			// issue new job, insert into job list
			jobQueue->add( (activeJobs[key] = new ChunkJob(this, key)) );

			return NULL;
		};
		
		void release(ChunkType *chunk) {
			if (chunk->refCount() <= 0 && active.count(*chunk)) {
				active.erase(*chunk);
				cached[*chunk] = chunk;
			}
		};
		
		void trim(int maxCachedSize) {
		};
		
	private:
		const Terrain *terrain;
		Generator generateChunk;
		RlhUtil::JobQueue *jobQueue;			// being worked on by external worker-threads
		int _levelStep;
		
		ChunkMap<ChunkType*> active;
		ChunkMap<ChunkType*> cached;
		
		// clear a map of chunks and delete all chunks therein
		void clearChunkMap(ChunkMap<ChunkType*> &map) {
			for (typename ChunkMap<ChunkType*>::iterator it = map.begin(); it != map.end(); ++it) {
				delete it->second;
			}
			map.clear();
		};
		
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
					generatedChunk = chunkDB->generateChunk(chunkDB->terrain, key);
				};
				
				virtual void done() {
					// has another thread been here before?
					if (chunkDB->cached.count(key) || chunkDB->active.count(key))
						delete generatedChunk;
					chunkDB->cached[key] = generatedChunk;
					chunkDB->activeJobs.erase(key);
				};
		};
		
		friend class ChunkJob;
		ChunkMap<ChunkJob*> activeJobs;
};

};


#endif /* __CHUNKDB_H__ */

