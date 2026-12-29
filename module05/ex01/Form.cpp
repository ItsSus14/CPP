#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form() : name("Unknown"), isSigned(false), gradeToSign(150), gradeToExecute(150)
{
}

// If a grade is out of range, construction is aborted by the exception.
Form::Form(const std::string &name, const int gradeToSign, const int gradeToExecute) : name(name), isSigned(false), gradeToSign(gradeToSign), gradeToExecute(gradeToExecute)
{
	if(gradeToSign < 1 || gradeToExecute < 1)
		throw GradeTooHighException();
	if(gradeToSign > 150 || gradeToExecute > 150)
		throw GradeTooLowException();
}

Form::Form(const Form &other) : name(other.name), isSigned(other.isSigned), gradeToSign(other.gradeToSign), gradeToExecute(other.gradeToExecute)
{
}

Form::~Form()
{
}

Form &Form::operator=(const Form &other)
{
	if(this != &other)
	{
		isSigned = other.isSigned;
	}
	return *this;
}

std::string Form::getName() const
{
	return name;
}

bool Form::getIsSigned() const
{
	return isSigned;
}

int Form::getGradeToSign() const
{
	return gradeToSign;
}

int Form::getGradeToExecute() const
{
	return gradeToExecute;
}

/* Signs the form if the bureaucrat's grade is high enough
* (1 is the highest), otherwise throws GradeTooLowException.
*/
void Form::beSigned(const Bureaucrat &other)
{
	if(other.getGrade() > gradeToSign)
		throw GradeTooLowException();
	
	isSigned = true;
}

const char *Form::GradeTooLowException::what() const throw()
{
	return "Grade Too Low!";
}

const char *Form::GradeTooHighException::what() const throw()
{
	return "Grade Too High!";
}


std::ostream& operator<<(std::ostream &os, const Form &other)
{
	os << "Form " << other.getName() << ", signed: " << (other.getIsSigned() ? "si" : "no") << ", grade to sign: " << other.getGradeToSign() << ", grade to execute: " << other.getGradeToExecute() << ".";
	return os;
}
