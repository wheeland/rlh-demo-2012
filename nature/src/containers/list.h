#ifndef __RLHLIST_H__
#define __RLHLIST_H__


namespace rlh {

/*
	// base class for list, only deals with void pointer
	class VoidPtrList {
	protected:
		// forward decl
		class AbstractIterator;
	
		class Element {
		protected:
			Element(void *v, Element *p, Element *n) : val(v), prev(p), next(n) {};
			void *val;
			Element *prev;
			Element *next;
			
			friend class VoidPtrList;
			friend class VoidPtrList::AbstractIterator;
		};
		
		class AbstractIterator {
		protected:
			VoidPtrList *list;
			Element *curr;
			
			AbstractIterator(VoidPtrList *l) : list(l), curr(l->head) {};
			AbstractIterator(VoidPtrList *l, void *value);
			void *next();
			void *val() const;
		public:
			bool hasNext() const;
			void remove();
			
			friend class VoidPtrList;
		};
		/*
		class ConstAbstractIterator {
		protected:
			const VoidPtrList *list;
			Element *curr;
			
			ConstAbstractIterator(const VoidPtrList *l, Element *e) : list(l), curr(e) {};
			void next();
			void *operator*() const;
		public:
			bool hasNext() const;
		};
		*/ /*
		
		Element *head;
		Element *tail;
		int listSize;
		
		VoidPtrList() : head(0), tail(0), listSize(0) {};
		~VoidPtrList() { clear(); };
		
		void remove(void *val);
//		void insert(AbstractIterator &iter, void *val);
		void *first() const;
		void *last() const;
		void add(void *elem);
		
	public:
		void clear();
		int size() const { return listSize; };
		bool empty() const { return (listSize == 0); };
	};
	
	template <class T> class List : public VoidPtrList {
	public:
		class Iterator : public VoidPtrList::AbstractIterator {
			Iterator(List *l) : AbstractIterator(l) {};
			Iterator(List *l, void *val) : AbstractIterator(l, val) {};
			T *next() { return (T*) AbstractIterator::next(); };
			T *operator*() const { return (T*) val(); };
		};
		
//		void remove(T *val) { VoidPtrList::remove(val); };
		AbstractIterator getIter(T *val) { return Iterator(this, val); };
		T *first() const { return (T*) VoidPtrList::first(); };
		T *last() const { return (T*) VoidPtrList::last(); };
		void add(T *elem) { VoidPtrList::add(elem); };
	};
*/

class ListData {
public:
	unsigned int size;
	unsigned int space;
	void **values;
	unsigned int refcount;
	
	ListData(unsigned int initialSpace = 0);
	ListData(ListData &other);
	~ListData();
	
	static void assertMutability(ListData **data);
	
	void reserve(unsigned int minspace);
	void add(void *val);
	void addAll(const ListData &other);
	bool remove(void *val, unsigned int startIndex = 0);
	unsigned int removeAll(void *val);
	
	void *at(unsigned int index) const;
	void *&at(unsigned int index);
};


template <typename T> class List {
protected:
	ListData *data;
	
public:
	List() : data(new ListData()) {};
	List(const List<T> &other) : data(other.data) {	data->refcount++; };
	~List() { if (--data->refcount == 0) delete data; };
	unsigned int size() { return data->size; };
	void add(T *val) { ListData::assertMutability(&data); data->add(val); };
	T *operator[](unsigned int n) const { return data->at(n); };
	T *operator[](unsigned int n) { ListData::assertMutability(&data); return data->at(n); };
};


} // namespace rlh


#endif /* __RLHLIST_H__ */

