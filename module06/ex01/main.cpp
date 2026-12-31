#include <iostream>
#include "Serializer.hpp"

// Serialize a Data address, deserialize it and check the result
static void testRoundTrip(Data *original)
{
	uintptr_t raw = Serializer::serialize(original);
	Data *result = Serializer::deserialize(raw);

	std::cout << "original:     " << original << std::endl;
	std::cout << "serialized:   " << raw << std::endl;
	std::cout << "deserialized: " << result << std::endl;
	std::cout << "same pointer: " << (result == original ? "yes" : "no") << std::endl;
	std::cout << "content:      " << result->name << ", " << result->value << std::endl;
}

int main()
{
	std::cout << "--- Test 1: object on the stack ---" << std::endl;
	Data data("first", 42);
	testRoundTrip(&data);

	std::cout << std::endl << "--- Test 2: object on the heap ---" << std::endl;
	Data *heap = new Data("second", -7);
	testRoundTrip(heap);

	std::cout << std::endl << "--- Test 3: same memory, not a copy ---" << std::endl;
	Data *alias = Serializer::deserialize(Serializer::serialize(heap));
	alias->value = 100;
	std::cout << "heap->value:  " << heap->value << std::endl;

	delete heap;
	return 0;
}
