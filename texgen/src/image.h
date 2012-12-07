#ifndef __TEXGEN_IMAGE_H__
#define __TEXGEN_IMAGE_H__

#include "vec.h"
#include "layer.h"
#include <cstring>
#include <string>

namespace TexGen {

// an image of given Size with Dim color dimensions of Type
template <class Type, unsigned int Size, unsigned int Dim>
class Image {
	public:
		typedef Layer<Type,Size> LayerType;
		enum { SIZE = Size };
		
		// constructors
		Image() {};
		Image(const Image &other) {
			memcpy(_layers, other._layers, Dim * sizeof(LayerType));
		};
		~Image() {};
		
		// layer getter
		LayerType& layer(unsigned int num) { 
			return _layers[(num < Dim) ? num : (Dim-1)]; };
		
		// get raw data as array
		unsigned char *createData() const {
			unsigned char *data = new unsigned char[Size*Size*Dim];
			for (int i = 0; i < Size*Size; i++) {
				for (int j = 0; j < Dim; j++) {
					data[Dim*i + j] = TypeTraits<Type>::toByte(_layers[j].data()[i]);
				}
			}
			return data;
		};
		
	protected:
		LayerType _layers[Dim];
};

template <class Type, unsigned int Size>
class ImageRGB : public Image<Type,Size,3> {
	public:
		ImageRGB() {};
		ImageRGB(const Image<Type,Size,3> &other) : Image<Type,Size,3>(other) {};
		
		ImageRGB(const Layer<Type,Size> &layer, const Vec3<Type> &color) {
			for (int i = 0; i < 3; i++) {
				Image<Type,Size,3>::_layers[i] = layer;
				Image<Type,Size,3>::_layers[i] *= color[i];
			}
		};
		
		inline typename Image<Type,Size,3>::LayerType& red() { return Image<Type,Size,3>::layer(0); }; 
		inline typename Image<Type,Size,3>::LayerType& green() { return Image<Type,Size,3>::layer(1); };
		inline typename Image<Type,Size,3>::LayerType& blue() { return Image<Type,Size,3>::layer(2); };
		
		Vec3<Type> at(unsigned int x, unsigned int y) const {
			return Vec3<Type>(Image<Type,Size,3>::_layers[0].at(x, y),
			                  Image<Type,Size,3>::_layers[1].at(x, y),
			                  Image<Type,Size,3>::_layers[2].at(x, y));
		};
};

}

#endif /* __TEXGEN_IMAGE_H__ */

