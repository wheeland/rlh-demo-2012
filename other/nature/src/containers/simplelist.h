#ifndef __SIMPLELIST_H__
#define __SIMPLELIST_H__


template <typename T>
struct SimpleList {
private:
	T *_values;
	int _size;
	int _capacity;
	
public:
	SimpleList(int capacity = 16)
		: _values(new T[capacity]), _size(0), _capacity(capacity) 
	{
	};

/*

// some stuff for not-so-trivial list handling..
private:
	void copyFrom(const SimpleList &other) {
		_size = other._size;
		_capacity = other._capacity;
		_values = new T[_capacity];
		for (int i = 0; i < _size; i++)
			_values[i] = other,_values[i];
	};

public:
	SimpleList(const SimpleList &other) {
		copyFrom(other);
	};

	SimpleList &operator=(const SimpleList &other) {
		delete [] _values;
		copyFrom(other);
	};
*/
	
	~SimpleList() { delete [] _values; };
	
	inline int size() const { return _size; };
	inline int capacity() const { return _capacity; };
	inline const T& operator[](unsigned int index) const { return _values[index]; };
	inline T* data() { return _values; };
	
	inline void add(const T &item) { _values[_size++] = item; };
};


#endif /* __SIMPLELIST_H__ */

