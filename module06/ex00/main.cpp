#include "ScalarConverter.hpp"
#include <string>

int main(int argc, char *argv[])
{
	if(argc == 1)
		return 1;
	std::string s = argv[1];
	ScalarConverter::convert(s);
	return 0;
}
