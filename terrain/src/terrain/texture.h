#ifndef __TERRAIN_TEXTURE_H__
#define __TERRAIN_TEXTURE_H__


#include "bitmap.h"
#include <string>


namespace Terrain {

class Texture {
	private:
		mutable int _bindSpot;
		std::string _name;
	
	public:
		Texture(const std::string &name = std::string("")) :_name(name), _bindSpot(-1) {};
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
		virtual Texture *createTexture(const Bitmap *bitmap, const std::string &name = "") = 0;
		
		static void setTextureManager(TextureManager *mgr);
		static TextureManager* instance();
};

}

#endif /* __TERRAIN_TEXTURE_H__ */

