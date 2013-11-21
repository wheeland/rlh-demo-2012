#ifndef __TEXGEN_LAYERPARSER_H__
#define __TEXGEN_LAYERPARSER_H__

#include "layer.h"

#include <sstream>
#include <cstdarg>
#include <cstdio>

namespace TexGen {

		
template <class T> struct SpecifierString {};
template <> struct SpecifierString<float> { static std::string str() { return "%g";}; };
template <> struct SpecifierString<int> { static std::string str() { return "%d";}; };
template <> struct SpecifierString<unsigned char> { static std::string str() { return "%hhu";}; };

class LayerParser {
	private:
		std::string str;
		int pos;
		std::string command;
		
		std::string args;
		int argPos;
		
		RlhUtil::Random *random;
		bool ownsRandom;
		
		bool wasError;
		std::string error;
		
		void setError(const char *c, ...) {
			if (!wasError) {
				char buf[4096];
				va_list args;
				va_start(args, c);
					vsprintf(buf, c, args);
				va_end(args);
				error = buf;
				wasError = true;
			}
		};
		
		bool readComma() {
			if (argPos == 0)
				return true;
			if (args.length() <= argPos) {
				setError("expected comma, found end of args");
				return false;
			}
			if (args[argPos++] != ',') {
				setError("expected comma, found %c", args[argPos-1]);
				return false;
			}
			return true;
		};
		
		template <class T>
		bool readType(T &dst) {
			T result;
			int n;
			if (!readComma())
				return false;
			std::string fmt = SpecifierString<T>::str() + "%n";
			if (sscanf(&args.c_str()[argPos], fmt.c_str(), &result, &n) != 1) {
				setError("expected %s, found %s", SpecifierString<T>::str().c_str(), &args.c_str()[argPos]);
				return false;
			}
			dst = result;
			argPos += n;
			return true;
		};
		
		bool extractCommandAndArgs() {
			size_t startPar = str.find('(', pos);
			size_t endPar = str.find(')', pos);
	
			if (startPar == std::string::npos || endPar == std::string::npos || endPar <= startPar) {
				setError("contains no matching parenthesis");
				return false;
			}
			
			command = str.substr(pos, startPar-pos);
			args = str.substr(startPar+1, endPar-startPar-1);
			argPos = 0;
			pos = endPar+1;
			
			return true;
		};
	
	public:
		LayerParser(const std::string &_str, RlhUtil::Random *r = 0)
			: str(_str), random(r ? r : new RlhUtil::Random(time(0))), ownsRandom(r == 0), wasError(false), pos(0)
		{};
		
		~LayerParser() {
			if (ownsRandom)
				delete random;
		};
		
		template <unsigned int Size, class Type>
		bool parseCommand(Layer<Size,Type> &layer) {
			if (!extractCommandAndArgs()) {
				return false;
			}
			
			if (command == "blur") {
				int radius = 1, count = 1;
				if (!readType<int>(radius) || !readType<int>(count))
					return false;
				while (count--)
					layer.gaussBlur(radius);
			}
			else if (command == "rand") {
				Type min, max;
				if (!readType<Type>(min) || !readType<Type>(max))
					return false;
				layer.fillRand(*random, min, max);
			}
			
			return true;
		};
		
		template <unsigned int Size, class Type>
		int parseAllCommands(Layer<Size,Type> &layer) {
			int c = 0;
			while (parseCommand(layer))
				c++;
			return c;
		};
		
		bool ok() const { return !wasError; };
		const std::string& errorMsg() const { return error; };
};

}


#endif /* __TEXGEN_LAYERPARSER_H__ */

