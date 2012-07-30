#ifndef __RLH_TREEMAP_H__
#define __RLH_TREEMAP_H__


#include <cstdlib>
#include <cstring>


class AbstractTreeMap {
public:
	// indexComparator(a,b) < 0: a < b.
	typedef int (*IndexComparator)(void*,int,int);
	// keyComparator(a,x) < 0: a < x
	typedef int (*KeyComparator)(void*,int,const void*);
	
	AbstractTreeMap(void *dataPtr, IndexComparator ic, KeyComparator kc);
	~AbstractTreeMap();
	
	// returns the index of the given key, or -1 if its not in the tree
	int get(const void *key) const;
	
	// adds the index into the tree, returns true if the element was not yet
	// in the tree, else false
	bool put(int index);
	
	// removes the index for the given key from the tree - returns the associated
	// index, if the key was in the tree, or -1 if it was not
	int remove(const void *key);
	
	// returns a sorted array of indices
	void getSortedElements(int *indices) const;
	
	void clear();

private:
	enum TreeColor { RBTREE_BLACK, RBTREE_RED };

	class TreeNode {
	public:
		TreeNode(TreeNode *_parent, int _index);
		~TreeNode();
		
		int *collectIndices(int *list);
		
		TreeColor color;
		int index;
		TreeNode *parent;
		TreeNode *left;
		TreeNode *right;
	};
	
	void *treeData;
	IndexComparator indexCompare;
	KeyComparator keyCompare;
	TreeNode *rootNode;
	int _size;
	
	static TreeNode *grandparent(TreeNode *node);
	static TreeNode *uncle(TreeNode *node);
	static TreeNode *sibling(TreeNode *node);
		
	TreeNode *findNode(TreeNode *node, const void *key) const;
	TreeNode *insertNode(TreeNode *node, int index, bool &existed);
	
	void replaceNode(TreeNode *oldNode, TreeNode *newNode);
	void insertCase1(TreeNode *node);
	void insertCase2(TreeNode *node);
	void insertCase3(TreeNode *node);
	void insertCase4(TreeNode *node);
	void insertCase5(TreeNode *node);
	
	void removeCase1(TreeNode *node);
	void removeCase2(TreeNode *node);
	void removeCase3(TreeNode *node);
	void removeCase4(TreeNode *node);
	void removeCase5(TreeNode *node);
	void removeCase6(TreeNode *node);
	
	void rotateLeft(TreeNode *node);
	void rotateRight(TreeNode *node);

public:
	inline int size() const { return _size; };
	
	class Iterator {
	public:
		Iterator(const AbstractTreeMap *map);
		bool hasNext();
		int next();
	private:
		bool started;
		TreeNode *tryNext();
		TreeNode *currNode;
	};
};

// forward decl
template <typename K, typename V> class TreeMapEntry;
template <typename K, typename V> class TreeMapEntryList;
template <typename K, typename V> class TreeMapIterator;

/**
 * TreeMap class.
 * Key class K has to implement "int operator-(const K &other)", which acts
 * as a compareTo() function.
 */
template <typename K, typename V> 
class TreeMap {
protected:
	AbstractTreeMap _treeMapImpl;
	
	// we store keys and values here in this class:
	int _space;
	K *_keys;
	V *_values;
	char *_spotTaken;
	
	V defaultValue;
	
	void enlargen() {
		int newSpace = _space << 1;
		
		K *newKeys = new K[newSpace];
		V *newValues = new V[newSpace];
		
		for (int i = 0; i < _space; i++) {
			newKeys[i] = _keys[i];
			newValues[i] = _values[i];
		}
		
		delete [] _keys;
		delete [] _values;
		
		_keys = newKeys;
		_values = newValues;
		
		_spotTaken = (char*) realloc(_spotTaken, newSpace * sizeof(char));
		memset(_spotTaken + _space, 0, _space * sizeof(char));
		_space *= 2;
	};
	
	int findEmptySpot() {
		for (int i = 0; i < _space; i++) {
			if (!_spotTaken[i])
				return i;
		}
		int result = _space;
		enlargen();
		return result;
	};
	
	static int indexCompare(void *thisMap, int index1, int index2) {
		TreeMap<K,V> *map = (TreeMap<K,V>*) thisMap;
		return map->_keys[index1] - map->_keys[index2];
	};
	
	static int keyCompare(void *thisMap, int index1, const void *key) {
		TreeMap<K,V> *map = (TreeMap<K,V>*) thisMap;
		K *other = (K*) key;
		return map->_keys[index1] - *other;
	};

public:
	TreeMap()
		: _treeMapImpl(this, indexCompare, keyCompare), _space(16), 
		  _keys(new K[16]),
		  _values(new V[16]),
		  _spotTaken((char*) calloc(16, sizeof(char))) {};
	
	~TreeMap() {
		free(_keys);
		free(_values);
		free(_spotTaken);
	};
	
	void clear() {
		_treeMapImpl.clear();
		memset(_spotTaken, 0, _space * sizeof(char));
	};
	
	bool contains(const K &key) const {
		return (_treeMapImpl.get(&key) >= 0);
	};
	
	inline int size() const { return _treeMapImpl.size(); };
	
	V& operator[](const K &key) {
		int index = _treeMapImpl.get(&key);
		
		if (index < 0) {
			index = findEmptySpot();
			_keys[index] = key;
			_values[index] = V();
			_spotTaken[index] = true;
			_treeMapImpl.put(index);
		}
		
		return _values[index];
	};
	
	V& insert(const K &key, const V &val) {
		(*this)[key] = val;
	};
	
	bool remove(const K &key) {
		int index = _treeMapImpl.remove(&key);
		
		if (index >= 0) {
			_spotTaken[index] = false;
			return true;
		}
		
		return false;
	};
	
	typedef TreeMapEntryList<K,V> EntryList;
	typedef TreeMapIterator<K,V> Iterator;
	
	inline EntryList entries() const;
	inline Iterator iterator()const;
	
	friend class TreeMapEntryList<K,V>;
	friend class TreeMapIterator<K,V>;
};


template <typename K, typename V> 
struct TreeMapEntry {
	~TreeMapEntry() {};
	K key;
	V value;
};


template <typename K, typename V> 
class TreeMapEntryList {
private:
	int _size;
	TreeMapEntry<K,V> *entries;
	
public:
	TreeMapEntryList(const TreeMap<K,V> &treeMap) {
	/*
		_size = treeMap._treeMapImpl.size();
		entries = new TreeMapEntry<K,V>[_size];
		TreeMapEntry<K,V> *currEntry = entries;
		
		TreeMapIterator<K,V> iter(treeMap);
		while (iter.hasNext()) {
			currEntry->value = iter.next();
			currEntry->key = iter.key();
			currEntry++;
		}
	/**/
		_size = treeMap._treeMapImpl.size();
		
		entries = new TreeMapEntry<K,V>[_size];
		int *indices = new int[_size];
		treeMap._treeMapImpl.getSortedElements(indices);
		
		for (int i = 0; i < _size; i++) {
			int index = indices[i];
			entries[i].key = treeMap._keys[index];
			entries[i].value = treeMap._values[index];
		}
		
		delete [] indices;
	/**/
	};
	~TreeMapEntryList() {
		delete [] entries;
	};
	const TreeMapEntry<K,V>& operator[](int n) {
		return entries[n];
	};
	inline int size() { return _size; };
};


template <typename K, typename V> 
class TreeMapIterator {
private:
	const TreeMap<K,V> &map;
	AbstractTreeMap::Iterator abstractIter;
	K currKey;
	V currValue;
public:
	TreeMapIterator(const TreeMap<K,V> &treeMap)
		: map(treeMap), abstractIter(&treeMap._treeMapImpl) {};
	
	inline bool hasNext() { return abstractIter.hasNext(); };

	const V& next() {
		int index = abstractIter.next();
		currKey = map._keys[index];
		currValue = map._values[index];
		return currValue;
	};
	
	inline const K& key() { return currKey; };
	inline const V& value() { return currValue; };
};


template <typename K, typename V> 
inline TreeMapEntryList<K,V> TreeMap<K,V>::entries() const {
	return TreeMapEntryList<K,V>(*this);
};

template <typename K, typename V> 
inline TreeMapIterator<K,V> TreeMap<K,V>::iterator() const {
	return TreeMapIterator<K,V>(*this);
};


#endif /* __RLH_TREEMAP_H__ */

