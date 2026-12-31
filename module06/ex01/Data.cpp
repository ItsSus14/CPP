#include "Data.hpp"

// Default constructor: empty name and value set to 0
Data::Data() : name(""), value(0)
{
}

// Builds a Data with the given name and value
Data::Data(const std::string &name, int value) : name(name), value(value)
{
}

// Copy constructor: copies both attributes
Data::Data(const Data &other) : name(other.name), value(other.value)
{
}

// Assignment operator: protects against self-assignment
Data &Data::operator=(const Data &other)
{
	if (this != &other)
	{
		name = other.name;
		value = other.value;
	}
	return *this;
}

Data::~Data()
{
}
