#include "formatstring.h"

#include <stdio.h>
#include <stdarg.h>


namespace RlhUtil {

std::string formatString(const char *fmt, ...)
{
	if (!fmt)
		return std::string();
	
	char buff[4096];
	va_list args;
	va_start(args, fmt);
	vsprintf(buff, fmt, args);
	va_end(args);
	
	return std::string(buff);
}

}
