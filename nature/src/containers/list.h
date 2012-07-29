#ifndef __RLHLIST_H__
#define __RLHLIST_H__


namespace rlh {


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

