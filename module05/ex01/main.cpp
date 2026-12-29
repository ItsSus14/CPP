#include "Bureaucrat.hpp"
#include "Form.hpp"

static void testInvalidBureaucrat(int grade)
{
    try
    {
        Bureaucrat b("Test", grade);
        std::cout << b << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Bureaucrat " << grade << ": " << e.what() << std::endl;
    }
}

static void testInvalidForm(int toSign, int toExecute)
{
    try
    {
        Form f("Test", toSign, toExecute);
        std::cout << f << std::endl;
    }
    catch (std::exception &e)
    {
        std::cout << "Form " << toSign << "/" << toExecute << ": "
            << e.what() << std::endl;
    }
}

static void testLimits()
{
    Bureaucrat top("Top", 1);
    Bureaucrat bottom("Bottom", 150);

    try
    {
        top.incrementGrade();
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
    try
    {
        bottom.decrementGrade();
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }
    std::cout << top << std::endl;      // ancora 1
    std::cout << bottom << std::endl;   // ancora 150
}

static void testSigning()
{
    Form tax("Tax Form", 50, 20);
    Bureaucrat peach("Peach", 51);
    Bureaucrat luigi("Luigi", 50);

    std::cout << tax << std::endl;
    peach.signForm(tax);                // fallisce per un solo grado
    std::cout << tax << std::endl;      // non firmato
    luigi.signForm(tax);                // grado uguale: riesce
    std::cout << tax << std::endl;      // firmato
}

int main()
{
    std::cout << "--- Gradi non validi ---" << std::endl;
    testInvalidBureaucrat(0);
    testInvalidBureaucrat(151);
    testInvalidForm(0, 20);
    testInvalidForm(50, 151);

    std::cout << "--- Limiti ---" << std::endl;
    testLimits();

    std::cout << "--- Firma ---" << std::endl;
    testSigning();
    return 0;
}
