#ifndef __CHUNKMAPPING_H__
#define __CHUNKMAPPING_H__


#include <containers/simplelist.h>
#include <containers/treemap.h>


// Struct that says something about the position and size of some 
// terrain-related entity, which is layed out in a quadtree.
// the root node has level = x = y = 0
struct ChunkKey {
	ChunkKey(int _x, int _y, int l) : x(_x), y(_y), level(l) {};
	ChunkKey() : x(0), y(0), level(0) {};

	int x;
	int y;
	int level;

	int operator-(const ChunkKey &other) const {
		if (level != other.level)
			return level - other.level;
		if (x != other.x)
			return x - other.x;
		return y - other.y;
	};
	
	bool operator==(const ChunkKey &other) const {
		return ((*this - other) == 0);
	};
	
	// returns a key that is a child key of this ChunkKey
	ChunkKey childKey(int which) const {
		return ChunkKey(2*x + (which%2), 2*y + (which/2), level+1);
	};
	
	ChunkKey parentKey() const {
		return ChunkKey(x/2, y/2, level-1);
	}
	
	// for the given total size, obtain the absolute extens of this chunk
	void getAbsolutes(int totalSize, int &startX, int &startY, int &size) const {
		size = totalSize >> level;
		startX = x * size;
		startY = y * size;
	};
};


// base class for different type of chunk data
class Chunk {
public:
	inline Chunk(const ChunkKey &k, int lUsed = 0) : key(k), lastUsed(lUsed) {};
	virtual ~Chunk() {};
	
	ChunkKey key;
	int lastUsed;
	
	virtual int memorySize() const = 0;
	
	static int prevUsed_c(const void *d1, const void *d2) {
		return (*((Chunk**)d1))->lastUsed - (*((Chunk**)d2))->lastUsed;
	};
};

/*
// Maps from ChunkKeys to void*
class ChunkMap {
private:
	// quadtree-node, identified by ChunkKey
	struct Node {
		ChunkKey key;
		Node *children[4];
		void *value;
		
		Node(const ChunkKey &k);
		~Node();
		void countValues(unsigned int &counter) const;
		void collectValues(SimpleList<void*> &into) const;
	};
	
	Node *rootNode;
	int totalSize;
	
	Node *find(Node *node, const ChunkKey &k, bool insert = false);

public:
	ChunkMap(int _totalSize);
	~ChunkMap();
	
	bool contains(const ChunkKey &key);
	void* &operator[](const ChunkKey &key);
	void remove(const ChunkKey &key);
	
	unsigned int size() const;
	SimpleList<void*> values() const;
	void clear();
};
*/

typedef TreeMap<ChunkKey, void*> ChunkMap;


#endif /* __CHUNKMAPPING_H__ */

