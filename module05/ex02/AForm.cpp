#include "AForm.hpp"
#include <string>
#include "Bureaucrat.hpp"

AForm::AForm(): name("Unknown"), isSigned(false), gradeToSign(150), gradeToExecute(150), target("Unknown")
{
}

AForm::AForm(const std::string &name, int gradeToSign, int gradeToExecute, const std::string &target) : name(name), isSigned(false),gradeToSign(gradeToSign), gradeToExecute(gradeToExecute), target(target)
{
	if(gradeToSign < 1)
		throw GradeTooHighException();
	else if(gradeToSign > 150)
		throw GradeTooLowException();
	if(gradeToExecute < 1)
		throw GradeTooHighException();
	else if(gradeToExecute > 150)
		throw GradeTooLowException();
}

AForm::AForm(const AForm &other): name(other.name), isSigned(other.isSigned), gradeToSign(other.gradeToSign), gradeToExecute(other.gradeToExecute), target(other.target)
{
}

AForm::~AForm()
{
}

AForm& AForm::operator=(const AForm &other)
{
	isSigned = other.isSigned;
	return (*this);
}

const std::string& AForm::getName() const
{
	return name;
}

bool AForm::getIsSigned() const
{
	return isSigned;
}

int AForm::getGradeToSign() const
{
	return gradeToSign;
}

int AForm::getGradeToExecute() const
{
	return gradeToExecute;
}

std::string AForm::getTarget() const
{
	return target;
}

void AForm::beSigned(const Bureaucrat &bureaucrat)
{
	if(bureaucrat.getGrade() <= gradeToSign)
		isSigned = true;
	else
		throw GradeTooLowException();
}

const char *AForm::GradeTooHighException::what() const throw()
{
	return ("Grade too high!");
}

const char *AForm::GradeTooLowException::what() const throw()
{
	return ("Grade too low!");
}

const char *AForm::FormNotSignedException::what() const throw()
{
	return ("Form not signed!");
}

void AForm::execute(const Bureaucrat &executor) const
{
	if(!isSigned)
		throw FormNotSignedException();
	if(executor.getGrade() > gradeToExecute)
		throw GradeTooLowException();
	executeAction();
}

std::ostream& operator<<(std::ostream& out, const AForm &form)
{
	out << "Form " << form.getName()
		<< ", signed: " << (form.getIsSigned() ? "yes" : "no")
		<< ", grade required to sign: " << form.getGradeToSign()
		<< ", grade required to execute: " << form.getGradeToExecute()
		<< ".";
	return out;
}
