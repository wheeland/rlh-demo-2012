#ifndef __SIMPLELIST_H__
#define __SIMPLELIST_H__


template <typename T>
struct SimpleList {
private:
	T *_values;
	int _size;
	int _capacity;
	
public:
	SimpleList(int capacity = 16) : _values(new T[capacity]), _size(0), _capacity(capacity) {};
	~SimpleList() { delete [] _values; };
	
	inline int size() const { return _size; };
	inline int capacity() const { return _capacity; };
	inline const T& operator[](unsigned int index) const { return _values[index]; };
	inline const T* data() const { return _values; };
	
	inline void add(const T &item) { _values[_size++] = item; };
};


#endif /* __SIMPLELIST_H__ */

