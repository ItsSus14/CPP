#include "Bureaucrat.hpp"

// Defaults to the lowest grade.
Bureaucrat::Bureaucrat() : name("unknown"), grade(150)
{
}

// The grade is validated before being assigned.
Bureaucrat::Bureaucrat(const std::string &name, int grade) : name(name)
{
	if(grade > 150)
		throw GradeTooLowException();
	else if(grade < 1)
		throw GradeTooHighException();
	this->grade = grade;
}

Bureaucrat::Bureaucrat(const Bureaucrat &other) : name(other.name), grade(other.grade)
{
}
// Copies the grade only: name is const and cannot be reassigned.
Bureaucrat& Bureaucrat::operator=(const Bureaucrat &other)
{
	if(this != &other)
		grade = other.grade;
	return *this;
}

Bureaucrat::~Bureaucrat()
{
}

std::string Bureaucrat::getName() const
{
	return name;
}

int Bureaucrat::getGrade() const
{
	return grade;
}

// Incrementing moves towards grade 1, decrementing towards 150.
// Both throw if the result would be out of range.
void Bureaucrat::incrementGrade()
{
	if(grade == 1)
		throw GradeTooHighException();
	grade--;
}

void Bureaucrat::decrementGrade()
{
	if(grade == 150)
		throw GradeTooLowException();
	grade++;
}

// Derived from std::exception so they can be caught generically.
const char *Bureaucrat::GradeTooHighException::what() const throw()
{
	return "The Grade is too high!";
}

const char *Bureaucrat::GradeTooLowException::what() const throw()
{
	return "The Grade is too low!";
}

// Prints "<name>, bureaucrat grade <grade>." without a trailing newline.
std::ostream &operator<<(std::ostream &os, const Bureaucrat &other)
{
	os << other.getName() << ", bureaucrat grade " << other.getGrade() << ".";
	return os;
}
