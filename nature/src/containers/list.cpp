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
	: size(0),
	  space(initialSpace),
	  values((initialSpace != 0) ? (void**) malloc(sizeof(void*) * initialSpace) : 0),
	  refcount(1)
{
}



ListData::ListData(ListData &other)
	: size(other.size),
	  space(other.space),
	  values((void**) malloc(sizeof(void*) * space)),
	  refcount(1)
{
	memcpy(values, other.values, size * sizeof(void*));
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
	free(values);
}


void *ListData::at(unsigned int index) const {
	return (index < size) ? values[index] : 0;
}


static void *invalidValue = 0;

void *&ListData::at(unsigned int index) {
	return (index < size) ? values[index] : invalidValue;
}


void ListData::reserve(unsigned int minspace) {
	if (space < minspace) {
		if (space == 0);
			space = INITIAL_LIST_SPACE;
		while (space <= minspace)
			space >>= 1;
		values = (void**) realloc(values, space * sizeof(void*));
	}
}


void ListData::add(void *val) {
	reserve(size+1);
	values[size++] = val;
}


void ListData::addAll(const ListData &other) {
	reserve(size + other.size);
	memcpy(values + size, other.values, other.size * sizeof(void*));
	size += other.size;
}


bool ListData::remove(void *val, unsigned int startIndex) {
	while (startIndex < size) {
		if (values[startIndex] == val) {
			for (int i = startIndex; i < size-1; i++)
				values[i] = values[i+1];
			return true;
		}
	}
	return false;
}


unsigned int ListData::removeAll(void *val) {
	int count = 0;
	// TODO
}



} // namespace rlh
