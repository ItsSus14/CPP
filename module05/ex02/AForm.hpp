#ifndef AFORM_HPP
#define AFORM_HPP
#include <string>
#include <iostream>
#include <exception>
#include <ostream>

class Bureaucrat;
class AForm
{
	private:
		const std::string name;
		bool isSigned;
		const int gradeToSign;
		const int gradeToExecute;
		const std::string target;
	public:
		AForm();
		AForm(const std::string &name, int gradeToSign, int gradeToExecute, const std::string &target);
		AForm(const AForm &other);
		virtual ~AForm();
		AForm& operator=(const AForm &other);
		const std::string& getName()const;
		bool getIsSigned() const;
		int getGradeToSign() const;
		int getGradeToExecute() const;
		std::string getTarget() const;
		void beSigned(const Bureaucrat &bureaucrat);
		class GradeTooHighException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		class GradeTooLowException : public std::exception
		{
			public:
				const char *what() const throw();
		};
		class FormNotSignedException : public std::exception
		{
			public:
				virtual const char *what() const throw();
		};
		void execute(const Bureaucrat &executor) const;
	protected:
		virtual void executeAction() const = 0;

};

std::ostream& operator<<(std::ostream& out, const AForm &form);


#endif
