#include "RobotomyRequestForm.hpp"
#include <string>
#include <cstdlib>

RobotomyRequestForm::RobotomyRequestForm(): AForm("RobotomyRequestForm", 72, 45, "Unknown")
{
}

RobotomyRequestForm::RobotomyRequestForm(const std::string &target): AForm("RobotomyRequestForm", 72, 45, target)
{
}

RobotomyRequestForm::~RobotomyRequestForm()
{
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm &other): AForm(other)
{
}

RobotomyRequestForm &RobotomyRequestForm::operator=(const RobotomyRequestForm &other)
{
	AForm::operator=(other);
	return *this;
}

void RobotomyRequestForm::executeAction() const
{
	std::cout << "**** BZZZZZZ DRRRRRR ****" << std::endl;
	if(std::rand() % 2 == 0)
		std::cout << getTarget() << " has been robotomized successfully." << std::endl;
	else
		std::cout << "The robotomy of " << getTarget() << " failed." << std::endl;
}
