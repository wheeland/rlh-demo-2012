#include <iostream>
#include <cstdlib>

#include "image.h"
#include "osgbinding.h"
#include "layerparser.h"


using namespace TexGen;


void writeColorRandImage(const std::string &command, const Vec3<float> &color, const std::string &path) {
	Layer<float,512> layer;
	LayerParser parser(command);
	parser.parseAllCommands(layer);
	ImageRGB<float,512> *img = new ImageRGB<float,512>(layer, color);
	writeImage(*img, path);
	delete img;
}



int main (int argc, char const* argv[])
{
	writeColorRandImage("rand(0,1)blur(5,2)blur(10,1)blur(20,1)", Vec3<float>(0.8,0.4,0.1), "rock.png");
	
	return 0;
}
