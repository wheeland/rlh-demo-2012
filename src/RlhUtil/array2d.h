#ifndef __RLH_UTIL_2DARRAY_H__
#define __RLH_UTIL_2DARRAY_H__


namespace RlhUtil
{

template <class T>
class Array2D {
	private:
		T *_data;
		T _invalidData;
		unsigned int _s;
		unsigned int _t;
		bool _clampCoords;
		
		void resize(unsigned int s, unsigned int t) {
			if (_data)
				delete [] _data;
			_s = s;
			_t = t;
			_data = new T[s*t];
		};
		
		void copyFrom(const Array2D &other) {
			for (unsigned int i = 0; i < _s * _t; i++)
				_data[i] = other._data[i];
		};
		
		// internal for at(x,y)..
		T* getAt(unsigned int s, unsigned int t) {
			if (_clampCoords) {
				if (s >= _s) s = _s-1;
				if (t >= _t) t = _t-1;
			}
			else if (!valid(s, t)) {
				return &_invalidData;
			}
			
			return &_data[s + t*_s];
		};
		
		// internal for at(x,y)..
		const T* getAt(unsigned int s, unsigned int t) const {
			if (_clampCoords) {
				if (s >= _s) s = _s-1;
				if (t >= _t) t = _t-1;
			}
			else if (!valid(s, t)) {
				return &_invalidData;
			}
			
			return &_data[s + t*_s];
		};
	
	public:
		// default constructor
		Array2D() : _data(0), _s(0), _t(0), _clampCoords(true) {};
		
		// copy constructor
		Array2D(const Array2D &other)
			: _data(new T[_s*_t]), _s(other._s), _t(other._st), _clampCoords(other._clampCoords)
		{
			copyFrom(other);
		};
		
		// size constructor
		Array2D(unsigned int s, unsigned int t, const T &defaultVal = T())
			: _data(new T[s*t]), _s(s), _t(t), _clampCoords(true)
		{
			fill(defaultVal);
		};
		
		// destructor	
		~Array2D() { delete [] _data; };
		
		// asignment operator
		const Array2D& operator=(const Array2D& other) {
			resize(other._s, other._t);
			copyFrom(other);
			return *this;
		};
		
		// fill with const value
		void fill(const T &value) {
			for (unsigned int i = 0; i < _s*_t; i++)
				_data[i] = value;
		};
		
		// coord validity
		inline bool valid(unsigned int s, unsigned int t) const {
			return (s < _s && t < _t);
		};
		
		// const access
		inline const T& at(unsigned int s, unsigned int t) const {
			return *getAt(s, t);
		};
		
		// access
		inline T& at(unsigned int s, unsigned int t) {
			return *getAt(s, t);
		};
		
		// const access
		inline const T& operator()(unsigned int s, unsigned int t) const {
			return *getAt(s, t);
		};
		
		// access
		inline T& operator()(unsigned int s, unsigned int t) {
			return *getAt(s, t);
		};
		
		// raw access
		inline T* data() {
			return _data;
		};
		
		// size getters
		inline unsigned int s() const { return _s; };
		inline unsigned int t() const { return _t; };
};

}

#endif /* __RLH_UTIL_2DARRAY_H__ */
