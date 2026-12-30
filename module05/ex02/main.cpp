#include <cstdlib>
#include <ctime>
#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

// signer can sign the form but has a grade too low to execute it
static void testForm(AForm &form, const Bureaucrat &signer)
{
    Bureaucrat intern("Intern", 150);
    Bureaucrat boss("Boss", 1);

    std::cout << std::endl << form << std::endl;
    boss.executeForm(form);      // errore: non firmato
    intern.signForm(form);       // errore: non può firmare
    signer.signForm(form);       // firma
    signer.executeForm(form);    // errore: non può eseguire
    boss.executeForm(form);      // riesce
}

int main()
{
    std::srand(std::time(NULL));

    ShrubberyCreationForm shrubbery("home");
    RobotomyRequestForm robotomy("Bender");
    PresidentialPardonForm pardon("Ford");

    testForm(shrubbery, Bureaucrat("Anna", 140));
    testForm(robotomy, Bureaucrat("Marco", 50));
    testForm(pardon, Bureaucrat("Luca", 10));

    std::cout << std::endl << "--- Robotomia ripetuta ---" << std::endl;
    Bureaucrat boss("Boss", 1);
    for (int i = 0; i < 6; i++)
        boss.executeForm(robotomy);
    return 0;
}
