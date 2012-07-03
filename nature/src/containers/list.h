#ifndef __RLHLIST_H__
#define __RLHLIST_H__


namespace rlh {
	// base class for list, only deals with void pointer
	class VoidPtrList {
	protected:
		class Element {
		protected:
			Element(void *v, Element *p, Element *n) : val(v), prev(p), next(n) {};
			void *val;
			Element *prev;
			Element *next;
		};
		
		class AbstractIterator {
		protected:
			VoidPtrList *list;
			Element *curr;
			
			AbstractIterator(VoidPtrList *l, Element *e) : list(l), curr(e) {};
			void *next();
			void *operator*() const;
		public:
			bool hasNext() const;
			void remove();
		};
		
		Element *first;
		Element *last;
		int listSize;
		
		VoidPtrList() : first(0), last(0), listSize(0);
		~VoidPtrList() { clear(); };
		
		void remove(AbstractIterator &iter);
//		void insert(AbstractIterator &iter, void *val);
		AbstractIterator getIter(void *elem) const;
		void *first() const;
		void *last() const;
		void add(void *elem);
		
	public:
		void clear();
		int size() const { return listSize; };
		bool empty() const { return (listSize == 0); };
	}
	
	template <class T> class List<T> : public VoidPtrList {
	
	}
};


#endif /* __RLHLIST_H__ */

