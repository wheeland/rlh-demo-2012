#ifndef __TEXGEN_IMAGE_H__
#define __TEXGEN_IMAGE_H__

#include "vec.h"
#include "layer.h"
#include <cstring>
#include <string>

namespace TexGen {

// an image of given Size with Dim color dimensions of Type
template <unsigned int Size, unsigned int Dim, class Type = float>
class Image {
	public:
		typedef Layer<Size,Type> LayerType;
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

template <unsigned int Size, class Type = float>
class ImageRGB : public Image<Size,3,Type> {
	public:
		ImageRGB() {};
		ImageRGB(const Image<Size,3,Type> &other) : Image<Size,3,Type>(other) {};
		
		ImageRGB(const Layer<Size,Type> &layer, const Vec3<Type> &color) {
			for (int i = 0; i < 3; i++) {
				Image<Size,3,Type>::_layers[i] = layer;
				Image<Size,3,Type>::_layers[i] *= color[i];
			}
		};
		
		inline typename Image<Size,3,Type>::LayerType& red() { return Image<Size,3,Type>::layer(0); }; 
		inline typename Image<Size,3,Type>::LayerType& green() { return Image<Size,3,Type>::layer(1); };
		inline typename Image<Size,3,Type>::LayerType& blue() { return Image<Size,3,Type>::layer(2); };
		
		Vec3<Type> at(unsigned int x, unsigned int y) const {
			return Vec3<Type>(Image<Size,3,Type>::_layers[0].at(x, y),
							  Image<Size,3,Type>::_layers[1].at(x, y),
							  Image<Size,3,Type>::_layers[2].at(x, y));
		};
};

}

#endif /* __TEXGEN_IMAGE_H__ */

