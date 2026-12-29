#include "Bureaucrat.hpp"
#include <iostream>
#include "Form.hpp"
#include <ostream>

Bureaucrat::Bureaucrat(const std::string &name, int grade) : name(name), grade(grade)
{
	if(grade < 1)
		throw GradeTooHighException();
	else if(grade > 150)
		throw GradeTooLowException();
}

Bureaucrat::Bureaucrat(const Bureaucrat &other) : name(other.name), grade(other.grade) 
{
}

Bureaucrat::~Bureaucrat()
{
}

Bureaucrat& Bureaucrat::operator=(const Bureaucrat &other)
{
	if(this != &other)
		grade = other.grade;
	return (*this);
}

int Bureaucrat::getGrade() const
{
	return grade;
}

const std::string& Bureaucrat::getName() const
{
	return name;
}

void Bureaucrat::incrementGrade()
{
	if (grade == 1)
		throw GradeTooHighException();
	else
		grade--;
}

void Bureaucrat::decrementGrade()
{
	if(grade == 150)
		throw GradeTooLowException();
	else
		grade++;
}

std::ostream& operator<<(std::ostream& os, const Bureaucrat &bureaucrat)
{
	os << bureaucrat.getName() << ", bureaucrat grade " << bureaucrat.getGrade() << ".";
	return os;
}

const char *Bureaucrat::GradeTooHighException::what() const throw()
{
	return ("Grade too high!");
}

const char *Bureaucrat::GradeTooLowException::what() const throw()
{
	return ("Grade too low!");
}

// Tries to sign the form and reports success or the reason of failure.
void Bureaucrat::signForm(Form &form) const
{
	try
	{
		form.beSigned(*this);
		std::cout << getName() << " signed " << form.getName() << std::endl;
	}
	catch (const Form::GradeTooLowException &e)
	{
		std::cout << getName() << " couldn't sign "
			<< form.getName() << " because " << e.what() << std::endl;
	}
}
