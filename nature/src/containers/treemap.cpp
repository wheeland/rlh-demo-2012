#include <containers/treemap.h>

#include <cstdio>


AbstractTreeMap::TreeNode::TreeNode(TreeNode *_parent, int _index)
	: color(RBTREE_RED), index(_index), parent(_parent), left(0), right(0) {}


AbstractTreeMap::TreeNode::~TreeNode() {
	delete left;
	delete right;
}



void AbstractTreeMap::getSortedElements(int *indices) const {
	if (rootNode)
		rootNode->collectIndices(indices);
}


int *AbstractTreeMap::TreeNode::collectIndices(int *list) {
	if (left)
		list = left->collectIndices(list);
	*(list++) = index;
	if (right)
		list = right->collectIndices(list);
	return list;
}


AbstractTreeMap::TreeNode *AbstractTreeMap::grandparent(AbstractTreeMap::TreeNode *node) {
	if (node && node->parent)
		return node->parent->parent;
	return 0;
}


AbstractTreeMap::TreeNode *AbstractTreeMap::uncle(AbstractTreeMap::TreeNode *node) {
	TreeNode *gp = grandparent(node);
	if (!gp)
		return 0;
	return (node->parent == gp->left) ? gp->right : gp->left;
}


AbstractTreeMap::TreeNode *AbstractTreeMap::sibling(AbstractTreeMap::TreeNode *node) {
	return (node == node->parent->left) ? node->parent->right : node->parent->left;
}




AbstractTreeMap::AbstractTreeMap(void *dataPtr, IndexComparator ic, KeyComparator kc)
	: treeData(dataPtr), indexCompare(ic), keyCompare(kc), rootNode(0), _size(0) {}


AbstractTreeMap::~AbstractTreeMap() {
	delete rootNode;
}


void AbstractTreeMap::clear() {
	delete rootNode;
	rootNode = 0;
	_size = 0;
}


void AbstractTreeMap::replaceNode(TreeNode *oldNode, TreeNode *newNode) {
    if (!oldNode->parent) {
        rootNode = newNode;
    } else {
        if (oldNode == oldNode->parent->left)
            oldNode->parent->left = newNode;
        else
            oldNode->parent->right = newNode;
    }
    if (newNode) {
        newNode->parent = oldNode->parent;
    }
}


AbstractTreeMap::TreeNode *AbstractTreeMap::findNode(TreeNode *node, const void *key) const {
	if (node == 0)
		return 0;
	
	int cmp = keyCompare(treeData, node->index, key);
	if (cmp == 0)
		return node;
	else if (cmp < 0)
		return findNode(node->right, key);
	else
		return findNode(node->left, key);
}


int AbstractTreeMap::get(const void *key) const {
	TreeNode *node = findNode(rootNode, key);
	return node ? node->index : -1;
}


bool AbstractTreeMap::put(int index) {
	if (rootNode == 0) {
		rootNode = new TreeNode(0, index);
		rootNode->color = RBTREE_BLACK;
		_size = 1;
		return true;
	}
	
	bool existed;
	TreeNode *node = insertNode(rootNode, index, existed);
	if (!existed) {
		insertCase1(node);
		_size++;
	}
	return !existed;
}


AbstractTreeMap::TreeNode *AbstractTreeMap::insertNode(TreeNode *node, int index, bool &existed) {
	int cmp = indexCompare(treeData, node->index, index);
	
	if (cmp == 0) {
		existed = true;
		return node;
	}
	if (cmp < 0 && node->right != 0)
		return insertNode(node->right, index, existed);
	if (cmp > 0 && node->left != 0)
		return insertNode(node->left, index, existed);
	
	TreeNode *newNode = new TreeNode(node, index);
	if (cmp < 0)
		node->right = newNode;
	else
		node->left = newNode;
		
	existed = false;
	return newNode;
}


void AbstractTreeMap::insertCase1(TreeNode *node) {
	if (node->parent == 0)
		node->color = RBTREE_BLACK;
	else
		insertCase2(node);
}


void AbstractTreeMap::insertCase2(TreeNode *node) {
	if (node->parent->color == RBTREE_BLACK)
		return;
	insertCase3(node);
}


void AbstractTreeMap::insertCase3(TreeNode *node) {
	TreeNode *u = uncle(node);
	
	if ((u != 0) && (u->color == RBTREE_RED)) {
		node->parent->color = RBTREE_BLACK;
		u->color = RBTREE_BLACK;
		TreeNode *gp = grandparent(node);
		gp->color = RBTREE_RED;
		insertCase1(gp);
	} else {
		insertCase4(node);
	}
}


void AbstractTreeMap::insertCase4(TreeNode *node) {
	TreeNode *gp = grandparent(node);
	
	if ((node == node->parent->right) && (node->parent == gp->left)) {
		rotateLeft(node->parent);
		node = node->left;
	} else if ((node == node->parent->left) && (node->parent == gp->right)) {
		rotateRight(node->parent);
		node = node->right;
	}
	insertCase5(node);
}


void AbstractTreeMap::insertCase5(TreeNode *node) {
	TreeNode *gp = grandparent(node);

	node->parent->color = RBTREE_BLACK;
	gp->color = RBTREE_RED;
	
	if (node == node->parent->left)
		rotateRight(gp);
	else
		rotateLeft(gp);
}


int AbstractTreeMap::remove(const void *key) {
	TreeNode *node = findNode(rootNode, key);
	
	if (!node)
		return -1;
	
	int index = node->index;
	
	// two non-leaf children - copy in-order predecessor content into node and
	// continue with the predecessor - it has at most one non-leaf children
	if (node->left && node->right) {
		TreeNode *pred = node->left;
		while (pred->right)
			pred = pred->right;
		node->index = pred->index;
		node = pred;
	}
	
	TreeNode *child = node->right ? node->right : node->left;
	if (node->color == RBTREE_BLACK) {
		node->color = child ? child->color : RBTREE_BLACK;
		removeCase1(node);
	}
	replaceNode(node, child);
	
	// delete node object - its not needed anymore
	node->left = node->right = 0;
	delete node;
	
	if (rootNode && rootNode->color == RBTREE_RED)
		rootNode->color = RBTREE_BLACK;
	
	_size--;
	
	return index;
}


void AbstractTreeMap::removeCase1(AbstractTreeMap::TreeNode *node) {
	if (node->parent)
		removeCase2(node);
}


void AbstractTreeMap::removeCase2(AbstractTreeMap::TreeNode *node) {
	TreeNode *sib = sibling(node);
	
	if (sib && sib->color == RBTREE_RED) {
		node->parent->color = RBTREE_RED;
		sib->color = RBTREE_BLACK;
		if (node == node->parent->left)
			rotateLeft(node->parent);
		else
			rotateRight(node->parent);
	}
	
	removeCase3(node);
}


void AbstractTreeMap::removeCase3(AbstractTreeMap::TreeNode *node) {
	TreeNode *sib = sibling(node);
	
	if (node->parent->color == RBTREE_BLACK
			&& sib->color == RBTREE_BLACK
			&& (!sib->left || sib->left->color == RBTREE_BLACK)
			&& (!sib->right || sib->right->color == RBTREE_BLACK)) {
		sib->color = RBTREE_RED;
		removeCase1(node->parent);
	} else 
		removeCase4(node);
}


void AbstractTreeMap::removeCase4(AbstractTreeMap::TreeNode *node) {
	TreeNode *sib = sibling(node);
	
	if (node->parent->color == RBTREE_RED
			&& sib->color == RBTREE_BLACK
			&& (!sib->left || sib->left->color == RBTREE_BLACK)
			&& (!sib->right || sib->right->color == RBTREE_BLACK)) {
		sib->color = RBTREE_RED;
		node->parent->color = RBTREE_BLACK;
	} else
		removeCase5(node);
}


void AbstractTreeMap::removeCase5(AbstractTreeMap::TreeNode *node) {
	TreeNode *sib = sibling(node);
	
	if (node == node->parent->left
			&& sib->color == RBTREE_BLACK
			&& (sib->left && sib->left->color == RBTREE_RED)
			&& (!sib->right || sib->right->color == RBTREE_BLACK)) {
		sib->color = RBTREE_RED;
		sib->left->color = RBTREE_BLACK;
		rotateRight(sib);
	}
	else if (node == node->parent->right
			&& sib->color == RBTREE_BLACK
			&& (sib->right && sib->right->color == RBTREE_RED)
			&& (!sib->left || sib->left->color == RBTREE_BLACK)) {
		sib->color = RBTREE_RED;
		sib->right->color = RBTREE_BLACK;
		rotateLeft(sib);
	}
	removeCase6(node);
}


void AbstractTreeMap::removeCase6(AbstractTreeMap::TreeNode *node) {
	TreeNode *sib = sibling(node);
	
	sib->color = node->parent->color;
	node->parent->color = RBTREE_BLACK;
	
	if (node == node->parent->left) {
		sib->right->color = RBTREE_BLACK;
		rotateLeft(node->parent);
	} else {
		sib->left->color = RBTREE_BLACK;
		rotateRight(node->parent);
	}
}


void AbstractTreeMap::rotateLeft(TreeNode *node) {
	TreeNode *r = node->right;
	replaceNode(node, r);
	node->right = r->left;
	if (r->left)
		r->left->parent = node;
	r->left = node;
	node->parent = r;
}


void AbstractTreeMap::rotateRight(TreeNode *node) {
	TreeNode *l = node->left;
	replaceNode(node, l);
	node->left = l->right;
	if (l->right)
		l->right->parent = node;
	l->right = node;
	node->parent = l;
}




AbstractTreeMap::Iterator::Iterator(const AbstractTreeMap *map) {
	currNode = map->rootNode;
	while (currNode && currNode->left)
		currNode = currNode->left;
	started = false;
}


bool AbstractTreeMap::Iterator::hasNext() {
	if (!started)
		return (currNode != 0);
	return (tryNext() != 0);
}


int AbstractTreeMap::Iterator::next() {
	if (started) {
		currNode = tryNext();
	}
	started = true;
	return currNode ? currNode->index : -1;
}


AbstractTreeMap::TreeNode *AbstractTreeMap::Iterator::tryNext() {
	if (!currNode)
		return 0;
		
	if (currNode->right) {
		TreeNode *node = currNode->right;
		while (node->left)
			node = node->left;
		return node;
	}
	
	TreeNode *node = currNode;
	while (node->parent && node == node->parent->right)
		node = node->parent;
	
	if (!node->parent)
		return 0;
		
	if (node == node->parent->left)
		return node->parent;
	return 0;
}

