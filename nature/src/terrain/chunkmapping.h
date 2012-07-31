#ifndef __CHUNKMAPPING_H__
#define __CHUNKMAPPING_H__


#include <containers/simplelist.h>
#include <containers/treemap.h>


// Struct that says something about the position and size of some 
// terrain-related entity, which is layed out in a quadtree.
// the root node has level = middleX = middleY = 0
struct ChunkKey {
	ChunkKey(int x, int y, int l) : middleX(x), middleY(y), level(l) {};
	ChunkKey() {};

	int middleX;
	int middleY;
	int level;
	
	bool operator==(const ChunkKey &other) const;
	
	int operator-(const ChunkKey &other) const {
		if (middleX != other.middleX)
			return middleX - other.middleX;
		if (middleY != other.middleY)
			return middleY - other.middleY;
		return level - other.level;
	};
	
	// returns a key that fits as a child key of this ChunkKey, assuming this
	// key had the given totalSize.
	ChunkKey childKey(int which, int totalSize) const;
};


// base class for different type of chunk data
class Chunk {
public:
	inline Chunk(const ChunkKey &k) : key(k) {};
	virtual ~Chunk() {};
	
	ChunkKey key;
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

