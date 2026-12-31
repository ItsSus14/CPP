#include "Serializer.hpp"
#include <stdint.h>
#include "Data.hpp"

Serializer::Serializer()
{
}

Serializer::Serializer(const Serializer &other)
{
	(void)other;
}

Serializer::~Serializer()
{
}

Serializer &Serializer::operator=(const Serializer &other)
{
	(void)other;
	return *this;
}

uintptr_t Serializer::serialize(Data *ptr)
{
	uintptr_t raw = reinterpret_cast<uintptr_t>(ptr);
	return  raw;
}

Data *Serializer::deserialize(uintptr_t raw)
{
	Data *p = reinterpret_cast<Data *>(raw);
	return p;
}
