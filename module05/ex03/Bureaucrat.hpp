#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP
#include <string>
#include <exception>
#include <ostream>

class AForm;
class Bureaucrat
{
	private:
		const std::string name;
		int grade;
	public:
		Bureaucrat();
		Bureaucrat(const std::string &name, int grade);
		~Bureaucrat();
		Bureaucrat(const Bureaucrat &other);
		Bureaucrat& operator=(const Bureaucrat &other);
		int getGrade() const;
		const std::string& getName() const;
		void incrementGrade();
		void decrementGrade();
		void signForm(AForm &form) const;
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
		void executeForm(const AForm &other) const;
};

std::ostream& operator<<(std::ostream& os, const Bureaucrat &bureaucrat);

#endif
