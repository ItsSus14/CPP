#include <cstdlib>
#include <ctime>
#include <iostream>
#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"

static void testIntern(const std::string &formName, const std::string &target)
{
    Intern intern;
    Bureaucrat boss("Boss", 1);

    std::cout << std::endl << "--- " << formName << " ---" << std::endl;
    AForm *form = intern.makeForm(formName, target);
    if (!form)
        return;
    std::cout << *form << std::endl;
    boss.signForm(*form);
    boss.executeForm(*form);
    delete form;
}

int main()
{
    std::srand(std::time(NULL));

    testIntern("shrubbery creation", "home");
    testIntern("robotomy request", "Bender");
    testIntern("presidential pardon", "Ford");
    testIntern("richiesta ferie", "Fry");
    return 0;
}
