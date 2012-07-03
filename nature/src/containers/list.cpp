#include "list.h"


bool VoidPtrList::AbstractIterator::hasNext() const {
	return (curr && curr->next);
}


void VoidPtrList::AbstractIterator::remove() {
	if (curr) {
		list->remove(this);
		curr = curr->next;
	}
}


void *VoidPtrList::AbstractIterator::next() {
	if (curr) {
		curr = curr->next;
	}
	return curr ? curr->val : 0;
}


void *VoidPtrList::AbstractIterator::operator*() const { 
	return curr ? curr->val : 0;
}


void *VoidPtrList::first() const {
	return first ? first->val : 0;
}


void *VoidPtrList::last() const {
	return last ? last->val : 0;
}
		

void VoidPtrList::remove(AbstractIterator &iter) {
	if (iter.curr && iter.list == this) {
		Element old = iter.curr;
		if (old->prev)
			old->prev->next = old->next;
		if (old->next)
			old->next->prev = old->prev;
		if (old == first)
			first = old->next;
		if (old == last)
			last = old->prev;
			
		iter.curr = old->next;
		delete old;
		listSize--;
	}
}


AbstractIterator VoidPtrList::getIter(void *elem) {
	Element *curr = first;
	while (curr) {
		if (curr->val == elem)
			break;
		curr = curr->next;
	}
	return AbstractIterator(this, c);
}



void VoidPtrList::add(void *elem) {
	if (!last) {
		first = last = new Element(elem, 0, 0);
	} else {
		last->next = new Element(elem, last, 0);
	}
	listSize++;
}


void VoidPtrList::clear() {
	Element *todelete, *curr = first;
	while (curr) {
		todelete = curr;
		curr = curr->next;
		delete todelete;
	}
	first = last = 0;
	listSize = 0;
}
