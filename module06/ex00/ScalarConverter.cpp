#include "ScalarConverter.hpp"
#include <string>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <cmath>
#include <iostream>
enum Type{ CHAR, INT, FLOAT, DOUBLE, INVALID};

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
	(void)other;
}

ScalarConverter::~ScalarConverter()
{
}

ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return *this;
}

static bool isChar(const std::string &s)
{
	if(s.length() == 1)
	{
		if(!std::isdigit(static_cast<unsigned char>(s[0])))
			return true;
	}
	return false;
}

static bool isInt(const std::string &s)
{
	std::string::size_type i = 0;

	if (s[0] == '+' || s[0] == '-')
		i = 1;
	if (i == s.length())
		return false;
	for (; i < s.length(); i++)
	{
		if (!std::isdigit(static_cast<unsigned char>(s[i])))
			return false;
	}
	return true;
}

static bool isDouble(const std::string &s)
{
	std::string::size_type i = 0;
	if(s[0] == '+' || s[0] == '-')
		i++;
	if(s.length() == i)
		return false;
	std::string::size_type dot = s.find('.');
	if(dot == std::string::npos || dot == i || dot == (s.length()-1))
		return false;
	dot = s.find('.', dot + 1);
	if(dot != std::string::npos)
		return false;
	for (; i < s.length(); i++)
	{
		if(!std::isdigit(static_cast<unsigned char>(s[i])) && s[i] != '.')
			return false;
	}
	return true;
}

static bool isFloat(const std::string &s)
{
	if(s.empty() || s[s.length()-1] != 'f')
		return false;
	return isDouble(s.substr(0, s.length()-1));
}

static Type detectType(const std::string &s)
{
	if(s == "nanf" || s == "+inff" || s == "-inff" || isFloat(s))
		return FLOAT;
	if(s == "nan" || s == "+inf" || s == "-inf" || isDouble(s))
		return DOUBLE;
	if(isChar(s))
		return CHAR;
	if(isInt(s))
		return INT;
	return INVALID;
}

static void printChar(double d)
{
	if (d != d || d < CHAR_MIN || d > CHAR_MAX)
	{
		std::cout << "char: impossible" << std::endl;
		return;
	}
	char c = static_cast<char>(d);
	if(!std::isprint(static_cast<unsigned char>(c)))
	{
		std::cout << "char: Non displayable" << std::endl;
		return;
	}
	std::cout << "char: '" << c << "'" << std::endl;
}

static void printInt(double d)
{
	if(d != d || d < INT_MIN || d > INT_MAX)
	{
		std::cout << "int: impossible" << std::endl;
		return;
	}
	int n = static_cast<int>(d);
	std::cout << "int: " << n << std::endl;

}

static void printFloat(double d)
{
	float f = static_cast<float>(d);
	std::cout << "float: " << f;
	if(f == std::floor(f) && std::fabs(f) < 1000000)
		std::cout << ".0";
	std::cout << "f" << std::endl;
}

static void printDouble(double d)
{
	std::cout << "double: " << d;
	if(d == std::floor(d) && std::fabs(d) < 1000000)
		std::cout << ".0";
	std::cout << std::endl;
}

static void printAll(double d)
{
	printChar(d);
	printInt(d);
	printFloat(d);
	printDouble(d);
}

void ScalarConverter::convert(const std::string &s)
{
	switch(detectType(s))
	{
		case CHAR:
			{
				char c = s[0];
				printAll(static_cast<double>(c));
				break;
			}
		case INT:
			{
				long big = std::strtol(s.c_str(), NULL, 10);
				if (big > INT_MAX || big < INT_MIN)
				{
					printAll(static_cast<double>(big));
					break;
				}
				int num = static_cast<int>(big);
				printAll(static_cast<double>(num));
				break;
			}
		case DOUBLE:
			{
				double num = std::strtod(s.c_str(), NULL);
				printAll(num);
				break;
			}
		case FLOAT:
			{
				float num = static_cast<float>(std::strtod(s.c_str(), NULL));
				printAll(static_cast<double>(num));
				break;
			}
		case INVALID:
			{
				std::cout << "Invalid type " << s << std::endl;
				break;
			}
	}
}
