#include "list.h"

#include <cstdlib>
#include <cstring>


#define INITIAL_LIST_SPACE 16

namespace rlh {

/*
VoidPtrAbstractIterator::AbstractIterator(VoidPtrList *l, void *value) {
	list = l;
	curr = l->head;
	while (curr) {
		if (curr->val == value)
			break;
		curr = curr->next;
	}
}


bool VoidPtrAbstractIterator::hasNext() const {
	return (curr && curr->next);
}


void VoidPtrAbstractIterator::remove() {
	if (curr) {
		Element *old = curr;
		if (old->prev)
			old->prev->next = old->next;
		if (old->next)
			old->next->prev = old->prev;
		if (old == list->head)
			list->head = old->next;
		if (old == list->tail)
			list->tail = old->prev;
		
		curr = old->next;
		delete old;
		list->listSize--;
		
		curr = curr->next;
	}
}


void *VoidPtrAbstractIterator::next() {
	if (curr) {
		curr = curr->next;
	}
	return curr ? curr->val : 0;
}


void *VoidPtrAbstractIterator::val() const { 
	return curr ? curr->val : 0;
}


void *VoidPtrfirst() const {
	return head ? head->val : 0;
}


void *VoidPtrlast() const {
	return tail ? tail->val : 0;
}


void VoidPtrremove(void *val) {
	AbstractIterator(this, val).remove();
}


void VoidPtradd(void *elem) {
	if (!tail) {
		head = tail = new Element(elem, 0, 0);
	} else {
		tail->next = new Element(elem, tail, 0);
	}
	listSize++;
}


void VoidPtrclear() {
	Element *todelete, *curr = head;
	while (curr) {
		todelete = curr;
		curr = curr->next;
		delete todelete;
	}
	head = tail = 0;
	listSize = 0;
}
*/


ListData::ListData(unsigned int initialSpace)
	: _size(0),
	  _space(initialSpace),
	  _values((initialSpace != 0) ? (void**) malloc(sizeof(void*) * initialSpace) : 0),
	  refcount(1)
{
}


ListData::ListData(ListData &other)
	: _size(other._size),
	  _space(other._space),
	  _values((void**) malloc(sizeof(void*) * _space)),
	  refcount(1)
{
	memcpy(_values, other._values, _size * sizeof(void*));
	other.refcount--;
}


void ListData::assertMutability(ListData **data) {
	ListData *old = *data;
	
	if (old->refcount > 1) {
		*data = new ListData(*old);
		old->refcount--;
	}	
}


ListData::~ListData() {
	free(_values);
}


void *ListData::at(unsigned int index) const {
	return (index < _size) ? _values[index] : 0;
}


static void *invalidValue = 0;

void *&ListData::at(unsigned int index) {
	if (index < _size) {
		return _values[index];
	} else {
		invalidValue = 0;
		return invalidValue;
	}
}


void ListData::reserve(unsigned int minspace) {
	if (_space < minspace) {
		if (_space == 0);
			_space = INITIAL_LIST_SPACE;
		while (_space <= minspace)
			_space >>= 1;
		_values = (void**) realloc(_values, _space * sizeof(void*));
	}
}


void ListData::add(void *val) {
	reserve(_size+1);
	_values[_size++] = val;
}


void ListData::addAll(const ListData &other) {
	reserve(_size + other._size);
	memcpy(_values + _size, other._values, other._size * sizeof(void*));
	_size += other._size;
}


bool ListData::remove(void *val, unsigned int startIndex) {
	while (startIndex < _size) {
		if (_values[startIndex] == val) {
			for (int i = startIndex; i < _size-1; i++)
				_values[i] = _values[i+1];
			return true;
		}
	}
	return false;
}


unsigned int ListData::removeAll(void *val) {
	// can be done much better TODO
	int count = 0;
	while (remove(val))
		count++;
	return count;
}



} // namespace rlh
