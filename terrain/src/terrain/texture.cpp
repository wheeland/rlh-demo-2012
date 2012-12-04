#include "texture.h"


namespace Terrain {

TextureManager *_instance = 0;

void TextureManager::setTextureManager(TextureManager *mgr) {
	if (!_instance)
		_instance = mgr;
}

TextureManager* TextureManager::instance() {
	return _instance;
}

}
