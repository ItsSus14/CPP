#ifndef FORM_HPP
#define FORM_HPP
#include <string>
#include <iostream>
#include <exception>

/* A form with a constant name and the grades required
*  to sign and execute it. It starts unsigned.
*/  
class Bureaucrat;
class Form
{
	private:
		const std::string name;
		bool isSigned;
		const int gradeToSign;
		const int gradeToExecute;
	public:
		Form();
		Form(const std::string &name, const int gradeToSign, const int gradeToExecute);
		Form(const Form &other);
		~Form();
		Form& operator=(const Form &other);
		std::string getName() const;
		bool getIsSigned() const;
		int getGradeToSign() const;
		int getGradeToExecute() const;
		void beSigned(const Bureaucrat &other);
		class GradeTooHighException : public std::exception
		{
			public:
				virtual const char *what() const throw(); 
		};
		class GradeTooLowException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
};

std::ostream& operator<<(std::ostream &os, const Form &form);

#endif
