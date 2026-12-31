#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

Base *generate(void)
{
	int r = std::rand() % 3;
	Base *res = NULL;
	switch(r)
	{
		case 0:
			{
				res = new A();
				break;
			}
		case 1:
			{
				res = new B();
				break;
			}
		case 2:
			{
				res = new C();
				break;
			}
	}
	return res;
}

void identify(Base *p)
{
	if(dynamic_cast<A *>(p) != NULL)
		std::cout << "È stato creato un oggetto A" << std::endl;
	else if(dynamic_cast<B *>(p) != NULL)
		std::cout << "È stato creato un oggetto B" << std::endl;
	else if(dynamic_cast<C *>(p) != NULL)
		std::cout << "È stato creato un oggetto C" << std::endl;
}

void identify(Base &p)
{
	try
	{
		A &a = dynamic_cast<A &>(p);
		(void)a;
		std::cout << "È A." << std::endl;
		return;

	}catch(std::exception &)
	{
	}

	try
	{
		B &b = dynamic_cast<B &>(p);
		(void)b;
		std::cout << "È B." << std::endl;
		return;
	}catch(std::exception &)
	{
	}

	try
	{
		C &c = dynamic_cast<C &>(p);
		(void)c;
		std::cout << "È C." << std::endl;
		return;
	}
	catch(std::exception &)
	{
	}
}

int main()
{
	std::srand(std::time(NULL));

	for (int i = 0; i < 5; i++)
	{
		std::cout << "--- Test " << i + 1 << " ---" << std::endl;

		Base *p = generate();

		std::cout << "pointer:   ";
		identify(p);
		std::cout << "reference: ";
		identify(*p);

		delete p;
	}
	return 0;
}
