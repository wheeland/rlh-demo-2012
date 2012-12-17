#ifndef __TERRAIN_ARRAY2D_H__
#define __TERRAIN_ARRAY2D_H__


template <class T>
class Array2D {
	private:
		T *_data;
		int _s;
		int _t;
		
		void resize(int s, int t) {
			if (_data)
				delete [] _data;
			_s = s;
			_t = t;
			_data = new T[s*t];
		};
		
		void copyFrom(const Array2D &other) {
			for (int i = 0; i < _s * _t; i++)
				_data[i] = other._data[i];
		};
	
	public:
		// default constructor
		Array2D() : _data(0), _s(0), _t(0) {};
		
		// copy constructor
		Array2D(const Array2D &other)
			: _data(new T[_s*_t]), _s(other._s), _t(other._st)
		{
			copyFrom(other);
		};
		
		// size constructor
		Array2D(unsigned int s, unsigned int t)
			: _data(new T[s*t]), _s(s), _t(t) {};
		
		// destructor	
		~Array2D() { delete [] _data; };
		
		// asignment operator
		const Array2D& operator=(const Array2D& other) {
			resize(other._s, other._t);
			copyFrom(other);
		};
		
		// coord validity
		inline bool valid(unsigned int s, unsigned int t) const {
			return (s < _s && t < _t);
		};
		
		// const access
		inline const T& at(unsigned int s, unsigned int t) const {
			return _data[s + t*_s];
		};
		
		// access
		inline T& at(unsigned int s, unsigned int t) {
			return _data[s + t*_s];
		};
		
		// size getters
		inline unsigned int s() const { return _s; };
		inline unsigned int t() const { return _t; };
};


#endif /* __TERRAIN_ARRAY2D_H__ */

