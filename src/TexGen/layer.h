#ifndef __TEXGEN_LAYER_H__
#define __TEXGEN_LAYER_H__

#include <cmath>

#include "RlhUtil/random.h"

namespace TexGen {

// one layer to hold color component data
template <unsigned int Size, class Type = float>
class Layer {
	protected:
		Type _data[Size*Size];
		Type _invalidPosition;
	
	public:
		// constructors
		Layer() {};
		explicit Layer(const Type &value) { fill(value); };
		explicit Layer(const Layer &other) { *this = other; };
		~Layer() {};
		
		// shifted copy of another layer
		Layer(const Layer &other, int shiftX, int shiftY) {
			for (int i = 0; i < Size; i++) {
				for (int j = 0; j < Size; j++) {
					int nx = (i+Size-shiftX) % Size;
					int ny = (j+Size-shiftY) % Size;
					_data[i + Size*j] = other._data[nx + Size*ny];
				}
			}
		};
		
		//
		// Getters
		//
		bool valid(unsigned int x, unsigned int y) const { return (x < Size) && (y < Size); };
		Type *data() { return _data; };
		const Type *data() const { return _data; };
		const Type& at(unsigned int x, unsigned int y) const { return valid(x,y) ? _data[y*Size+x] : _invalidPosition; };
		Type& at(unsigned int x, unsigned int y) { return valid(x,y) ? _data[y*Size+x] : _invalidPosition; };
		
		//
		// Multiplication by static factor
		//
		Layer& operator*=(float t) {
			for (int i = 0; i < Size*Size; i++)
				_data[i] *= t;
			return *this;
		};
		Layer operator*(float t) { return (Layer(*this) *= t); };
		
		//
		// Addition of another layer
		//
		Layer& operator+=(const Layer& other) {
			for (int i = 0; i < Size*Size; i++)
				_data[i] = _data[i] + other._data[i];
			return *this;
		};
		Layer operator+(const Layer &other) { return (Layer(*this) += other); };
		
		//
		// Generators
		//
		Layer& fill(const Type &value) {
			for (int i = 0; i < Size*Size; i++) _data[i] = value;
		};
		
		Layer& fillRand(RlhUtil::Random &r) { return fillRand(r, 0, TypeTraits<Type>::max()); };
		
		Layer& fillRand(RlhUtil::Random &r, Type min, Type max) {
			for (int i = 0; i < Size*Size; i++) {
				_data[i] = TypeTraits<Type>::rand(r, min, max);
			}
			return *this;
		};
		
		//
		// Modifiers
		//
		Layer& scale(Type min, Type max) {
			for (int i = 0; i < Size*Size; i++) {
				_data[i] = min + TypeTraits<Type>::mul(_data[i], max-min);
			}
		};
		
		Layer& gaussBlur(unsigned int radius, bool tile = true) {
			// build kernel
			float kernelTotal = 0.0f, *kernel = new float[radius+1];
			for (int i = 0; i <= radius; i++) {
				kernel[i] = exp(-i*i);
				kernelTotal += (i == 0) ? kernel[i] : 2.0f*kernel[i];
			}
			for (int i = 0; i <= radius; i++)
				kernel[i] /= kernelTotal;
			
			// apply horizontally to newly allocated array
			Type *newVals = new Type[Size*Size];
			for (int x = 0; x < Size; x++) {
				for (int y = 0; y < Size; y++) {
					Type &result = newVals[x + Size*y];
					
					result = at(x, y) * kernel[0];
					for (int i = 1; i <= radius; i++) {
						result += at((x+i) % Size, y) * kernel[i];
						result += at((x+Size-i) % Size, y) * kernel[i];
					}
				}
			}
			
			// apply vertically to original buffer
			for (int x = 0; x < Size; x++) {
				for (int y = 0; y < Size; y++) {
					Type &result = _data[x + Size*y];
					
					result = newVals[x + Size*y] * kernel[0];
					for (int i = 1; i <= radius; i++) {
						result += newVals[x + Size*((y+i) % Size)] * kernel[i];
						result += newVals[x + Size*((y+Size-i) % Size)] * kernel[i];
					}
				}
			}
			
			delete kernel;
			delete newVals;
			return *this;
		};
};

}

#endif /* __TEXGEN_LAYER_H__ */

