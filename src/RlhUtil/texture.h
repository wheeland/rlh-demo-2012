#ifndef __RLH_UTIL_TEXTURE_H__
#define __RLH_UTIL_TEXTURE_H__


#include "RlhUtil/bitmap.h"
#include <string>


namespace RlhUtil {


class Texture {
	private:
		mutable int _bindSpot;
		std::string _name;
	
	public:
		Texture(const std::string &name = std::string("")) : _bindSpot(-1), _name(name) {};
		virtual ~Texture() {};
		
		void bind(int unit) const { _bindSpot = unit; };
		inline void unbind() const { _bindSpot = -1; };
		inline bool bound() const { return (_bindSpot >= 0); };
		inline int unit() const { return _bindSpot; };
		
		enum WrapMode { CLAMP_TO_EDGE, MIRROR, REPEAT };
		virtual void setWrapMode(WrapMode mode) = 0;
		
		enum FilterMode { NEAREST, LINEAR };
		virtual void setMinFilter(FilterMode mode) = 0;
		virtual void setMagFilter(FilterMode mode) = 0;
		
		inline const std::string name() const { return _name; };
};

class TextureManager {
	public:
		virtual Texture *loadTexture(const std::string &path) = 0;
		virtual Texture *createTexture(
			const Bitmap *bitmap, int firstComponent = 0, int componentCount = -1,
			const std::string &name = ""
		) = 0;
		Texture *generateNoiseTexture(unsigned int size, unsigned int components, float phases);
		
		static void setTextureManager(TextureManager *mgr);
		static TextureManager* instance();
};


} // namespace

#endif /* __RLH_UTIL_TEXTURE_H__ */

