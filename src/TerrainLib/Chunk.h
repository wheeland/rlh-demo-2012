#ifndef __TERRAIN_LIB_CHUNK_H__
#define __TERRAIN_LIB_CHUNK_H__


#include <map>
#include <string>
#include <cstdio>


namespace Terrain {

// Struct that says something about the position and size of some 
// terrain-related entity, which is layed out in a quadtree.
// the root node has level = x = y = 0
struct ChunkKey {
	private:
		int _x;
		int _y;
		int _level;

	public:
		ChunkKey(int x, int y, int l) : _x(x), _y(y), _level(l) {};
		ChunkKey(const ChunkKey &other) : _x(other._x), _y(other._y), _level(other._level) {};
		ChunkKey() : _x(0), _y(0), _level(0) {};

		int operator-(const ChunkKey &other) const {
			if (_level != other._level)
				return _level - other._level;
			if (_x != other._x)
				return _x - other._x;
			return _y - other._y;
		};
	
		bool operator==(const ChunkKey &other) const {
			return ((*this - other) == 0);
		};
	
		bool operator<(const ChunkKey &other) const {
			return ((*this - other) < 0);
		};
	
		// returns a key that is a child key of this ChunkKey
		ChunkKey childKey(int which) const {
			return ChunkKey(2*_x + (which%2), 2*_y + (which/2), _level+1);
		};
	
		ChunkKey parentKey() const {
			return ChunkKey(_x/2, _y/2, _level-1);
		}
	
		// for the given total size, obtain the absolute extens of this chunk
		template <class Type>
		void getAbsolutes(Type totalSize, Type &startX, Type &startY, Type &size) const {
			size = totalSize / (1 << _level);
			startX = _x * size - totalSize / 2.0f;
			startY = _y * size - totalSize / 2.0f;
		};
	
		inline int x() const { return _x; };
		inline int y() const { return _y; };
		inline int level() const { return _level; };
		
		std::string keyToString() const {
			char buf[128];
			sprintf(buf, "x=%d, y=%d, level=%d", _x, _y, _level);
			return std::string(buf);
		};
};


// base class for different type of chunk data
class Chunk : public ChunkKey {
	private:
		int _lastUsed;
		int _refCount;
	
	public:
		inline Chunk(const ChunkKey &k, int lUsed = 0)
			: ChunkKey(k), _lastUsed(lUsed), _refCount(0) {};
		virtual ~Chunk() {};

		void touch(int timestamp) {
			_lastUsed = timestamp;
		};
	
		inline int lastUsed() const { return _lastUsed; };
	
		static int prevUsed_c(const void *d1, const void *d2) {
			return (*((Chunk**)d1))->_lastUsed - (*((Chunk**)d2))->_lastUsed;
		};
		
		inline void ref() { _refCount++; };
		inline int unref() { return --_refCount; };
		inline int refCount() const { return _refCount; };
};


// maps from ChunkKeys to given value type
template <class T>
class ChunkMap : public std::map<ChunkKey, T> {
	public:
		ChunkMap() {};
		ChunkMap(const std::map<ChunkKey, T> &other) : std::map<ChunkKey, T>(other) {};
		~ChunkMap() {};
};


};


#endif /* __TERRAIN_LIB_CHUNK_H__ */

