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
private:
	unsigned int _size;
	unsigned int _space;
	void **_values;

public:
	unsigned int refcount;
	ListData(unsigned int initialSpace = 0);
	ListData(ListData &other);
	~ListData();
	
	inline unsigned int size() { return _size; };
	
	static void assertMutability(ListData **data);
	
	void reserve(unsigned int minspace);
	void add(void *val);
	void addAll(const ListData &other);
	bool remove(void *val, unsigned int startIndex = 0);
	unsigned int removeAll(void *val);
	
	void *at(unsigned int index) const;
	void *&at(unsigned int index);
};


class AbstractPtrList {
protected:
	ListData *data;
	
public:
	AbstractPtrList(int initialSpace = 0) : data(new ListData(initialSpace)) {};
	AbstractPtrList(const AbstractPtrList &other) : data(other.data) {	data->refcount++; };
	~AbstractPtrList() { if (--data->refcount == 0) delete data; };
	void add(void *val) { ListData::assertMutability(&data); data->add(val); };
	inline unsigned int size() { return data->size(); };
	void *operator[](unsigned int n) const { return data->at(n); };
	void *&operator[](unsigned int n) { ListData::assertMutability(&data); return data->at(n); };
	
};


template <typename T> class List {
protected:
	AbstractPtrList list;
	
public:
	List(int initialSpace = 0) : list(initialSpace) {};
	List(const List<T> &other) : list(other.list) {};
	~List() {};
	
	inline unsigned int size() { return list.size(); };
	inline void add(T *val) { list.add(val); };
	inline T *operator[](unsigned int n) const { return list[n]; };
	inline T *&operator[](unsigned int n) { return list[n]; };
};


} // namespace rlh


#endif /* __RLHLIST_H__ */

