#ifndef DATA_HPP
#define DATA_HPP

#include <string>

// Simple non-empty structure used to test the Serializer
struct Data
{
	std::string name;
	int         value;

	Data();
	Data(const std::string &name, int value);
	Data(const Data &other);
	Data &operator=(const Data &other);
	~Data();
};

#endif
