#include "Bureaucrat.hpp"
#include <iostream>
#include <exception>

int main()
{
    std::cout << "===== CONSTRUCTOR TESTS =====" << std::endl;

    try
    {
        Bureaucrat b1("Mario", 50);
        std::cout << b1 << std::endl;

        Bureaucrat b2("Luigi", 1);
        std::cout << b2 << std::endl;

        Bureaucrat b3("Peach", 150);
        std::cout << b3 << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    std::cout << "\n===== INVALID CONSTRUCTOR TESTS =====" << std::endl;

    try
    {
        Bureaucrat invalidHigh("Bowser", 0);
        std::cout << invalidHigh << std::endl;
    }
    catch (const Bureaucrat::GradeTooHighException &e)
    {
        std::cerr << "GradeTooHighException: " << e.what() << std::endl;
    }

    try
    {
        Bureaucrat invalidLow("Yoshi", 151);
        std::cout << invalidLow << std::endl;
    }
    catch (const Bureaucrat::GradeTooLowException &e)
    {
        std::cerr << "GradeTooLowException: " << e.what() << std::endl;
    }

    std::cout << "\n===== INCREMENT TESTS =====" << std::endl;

    try
    {
        Bureaucrat b4("Toad", 2);

        std::cout << "Before: " << b4 << std::endl;
        b4.incrementGrade();
        std::cout << "After:  " << b4 << std::endl;

        b4.incrementGrade();
    }
    catch (const Bureaucrat::GradeTooHighException &e)
    {
        std::cerr << "Increment error: " << e.what() << std::endl;
    }

    std::cout << "\n===== DECREMENT TESTS =====" << std::endl;

    try
    {
        Bureaucrat b5("Donkey Kong", 149);

        std::cout << "Before: " << b5 << std::endl;
        b5.decrementGrade();
        std::cout << "After:  " << b5 << std::endl;

        b5.decrementGrade();
    }
    catch (const Bureaucrat::GradeTooLowException &e)
    {
        std::cerr << "Decrement error: " << e.what() << std::endl;
    }

    std::cout << "\n===== COPY CONSTRUCTOR TEST =====" << std::endl;

    Bureaucrat original("Link", 42);
    Bureaucrat copy(original);

    std::cout << "Original: " << original << std::endl;
    std::cout << "Copy:     " << copy << std::endl;

    std::cout << "\n===== ASSIGNMENT OPERATOR TEST =====" << std::endl;

    Bureaucrat first("Samus", 30);
    Bureaucrat second("Kirby", 80);

    std::cout << "Before assignment:" << std::endl;
    std::cout << "First:  " << first << std::endl;
    std::cout << "Second: " << second << std::endl;

    first = second;

    std::cout << "After assignment:" << std::endl;
    std::cout << "First:  " << first << std::endl;
    std::cout << "Second: " << second << std::endl;

    std::cout << "\n===== GETTERS TEST =====" << std::endl;

    std::cout << "Name: " << original.getName() << std::endl;
    std::cout << "Grade: " << original.getGrade() << std::endl;

    return 0;
}

