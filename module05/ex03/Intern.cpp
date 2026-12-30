#include "Intern.hpp"
#include <string>
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include <iostream>

typedef AForm *(*Creator)(const std::string &);

Intern::Intern()
{
}

Intern::Intern(const Intern &other)
{
	(void)other;
}

Intern::~Intern()
{
}

Intern &Intern::operator=(const Intern &other)
{
	(void)other;
	return *this;
}

static AForm *createPresidentialPardon(const std::string &target)
{
	return new PresidentialPardonForm(target);
}

static AForm *createRobotomyRequest(const std::string &target)
{
	return new RobotomyRequestForm(target);
}

static AForm *createShrubberyCreation(const std::string &target)
{
	return new ShrubberyCreationForm(target);
}

AForm *Intern::makeForm(const std::string &nameForm, const std::string &target)
{
	std::string forms[3] = {"presidential pardon",
				"robotomy request",
				"shrubbery creation"};
	const Creator creators[3] = {&createPresidentialPardon,
					&createRobotomyRequest,
					&createShrubberyCreation};
	for(int i = 0; i < 3; i++)
	{
		if(forms[i] == nameForm)
		{
			std::cout << "Intern creates " << forms[i] << std::endl;
			return creators[i](target);
		}
	}
	std::cout << "Form " << nameForm << " not found!" << std::endl;
	return NULL;
}
