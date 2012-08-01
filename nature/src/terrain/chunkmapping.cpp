#include <terrain/chunkmapping.h>

#include <cstring>


bool ChunkKey::operator==(const ChunkKey &other) const {
	return (middleX == other.middleX)
			&& (middleY == other.middleY)
			&& (level == other.level);
}


ChunkKey ChunkKey::childKey(int which) const {
	return ChunkKey(2*x + (which%2), 2*y + (which/2), level+1);
}


void ChunkKey::getAbsolutes(int totalSize, int &startX, int &startY, int &size) const {
	size = totalSize >> level;
	startX = fac * size;
	startY = fac * size;
}


/*
ChunkMap::Node::Node(const ChunkKey &k) 
	: key(k), value(0)
{
	memset(children, 0, 4*sizeof(Node*));
}


ChunkMap::Node::~Node() {
	for (int i = 0; i < 4; i++)
		delete children[i];
}


void ChunkMap::Node::countValues(unsigned int &counter) const {
	if (value)
		counter++;
	for (int i = 0; i < 4; i++)
		if (children[i])
			children[i]->countValues(counter);
}


void ChunkMap::Node::collectValues(SimpleList<void*> &into) const {
	if (value)
		into.add(value);
	for (int i = 0; i < 4; i++)
		if (children[i])
			children[i]->collectValues(into);
}


// finds the node with the given ChunkKey within the given root-node.
// if insert==true, we will insert new nodes in the tree, so that we
// will ultimately be able to return the corresponding node.
// if insert==false, this may return 0 if key is not in the tree
ChunkMap::Node *ChunkMap::find(ChunkMap::Node *node, const ChunkKey &k, bool insert) {
	const ChunkKey &nodeKey = node->key;
	
	if (nodeKey == k) {
		return node;
	}
	
	// search children, calculate child's index first
	int childIndex = 0;
	if (k.middleX > nodeKey.middleX)
		childIndex++;
	if (k.middleY > nodeKey.middleY)
		childIndex += 2;
	
	// we may have to insert the child first, if insert==true
	if (!node->children[childIndex]) {
		if (!insert)
			return 0;
		
		ChunkKey subKey = nodeKey.childKey(childIndex, totalSize >> nodeKey.level);
		node->children[childIndex] = new Node(subKey);
	}
	
	return find(node->children[childIndex], k, insert);
}


ChunkMap::ChunkMap(int _totalSize)
	: rootNode(new Node(ChunkKey(0, 0, 0))), totalSize(_totalSize)
{
}


ChunkMap::~ChunkMap() { 
	delete rootNode; 
}


bool ChunkMap::contains(const ChunkKey &key) {
	Node *node = find(rootNode, key, false);
	return (node && node->value);
}


void* &ChunkMap::operator[](const ChunkKey &key) {
	return find(rootNode, key, true)->value;
}


void ChunkMap::remove(const ChunkKey &key) {
	Node *node = find(rootNode, key, false);
	if (node) {
		node->value = 0;
	}
}


unsigned int ChunkMap::size() const { 
	unsigned int s = 0;
	rootNode->countValues(s);
	return s;
}


SimpleList<void*> ChunkMap::values() const {
	unsigned int s = 0;
	rootNode->countValues(s);
	
	SimpleList<void*> result(s+5);
	rootNode->collectValues(result);
	return result;
}


void ChunkMap::clear() {
	delete rootNode;
	rootNode = new Node(ChunkKey(0, 0, 0));
}
*/
