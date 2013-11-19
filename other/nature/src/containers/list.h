#ifndef __RLHLIST_H__
#define __RLHLIST_H__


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
	
	inline const void ** data() const { return (const void **)_values; };
};


class AbstractPtrList {
protected:
	ListData *_data;
	
public:
	AbstractPtrList(int initialSpace = 0) : _data(new ListData(initialSpace)) {};
	AbstractPtrList(const AbstractPtrList &other) : _data(other._data) { _data->refcount++; };
	~AbstractPtrList() { if (--_data->refcount == 0) delete _data; };
	void add(void *val) { ListData::assertMutability(&_data); _data->add(val); };
	inline unsigned int size() const { return _data->size(); };
	void *operator[](unsigned int n) const { return _data->at(n); };
	void *&operator[](unsigned int n) { ListData::assertMutability(&_data); return _data->at(n); };
	inline const void ** data() const { return _data->data(); };
};


template <typename T> class PtrList {
protected:
	AbstractPtrList list;
	
public:
	PtrList(int initialSpace = 0) : list(initialSpace) {};
	PtrList(const PtrList<T> &other) : list(other.list) {};
	~PtrList() {};
	
	inline unsigned int size() const { return list.size(); };
	inline void add(T *val) { list.add((void*) val); };
	inline T *operator[](unsigned int n) const { return (T*)list[n]; };
	inline T *&operator[](unsigned int n) { return (T*&)list[n]; };
	inline const T ** data() const { return (const T**)list.data(); };
};


#endif /* __RLHLIST_H__ */

