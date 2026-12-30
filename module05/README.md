# C++ Module 05: Repetition and Exceptions

42 school project written in **C++98**. A small "bureaucracy" simulation used to practise exceptions, abstract classes and polymorphism.

## Exercises

| Directory | Content | Main concepts |
|---|---|---|
| `ex00` | `Bureaucrat`, with a constant name and a grade from 1 (highest) to 150 (lowest) | custom exceptions, `try` / `catch`, operator overloading |
| `ex01` | `Form`, which a bureaucrat can sign | forward declarations, interaction between classes |
| `ex02` | Abstract `AForm` and three concrete forms | pure virtual functions, polymorphism, file output |
| `ex03` | `Intern`, which creates forms by name | factory, array of function pointers |

## Forms

| Form | Name used by the intern | Sign | Execute | Action |
|---|---|---|---|---|
| `ShrubberyCreationForm` | `shrubbery creation` | 145 | 137 | writes ASCII trees to `<target>_shrubbery` |
| `RobotomyRequestForm` | `robotomy request` | 72 | 45 | drilling noises, succeeds 50% of the time |
| `PresidentialPardonForm` | `presidential pardon` | 25 | 5 | the target is pardoned by Zaphod Beeblebrox |

## Build and run

Each exercise has its own `Makefile`.

```bash
cd ex03
make
./bureaucrat
```

| Rule | Effect |
|---|---|
| `make` | builds the program |
| `make clean` | removes object files |
| `make fclean` | removes object files and the executable |
| `make re` | rebuilds from scratch |

Compilation flags: `-Wall -Wextra -Werror -std=c++98`.

## Design notes

- **Checks in one place:** `AForm::execute()` verifies the signature and the grade, then calls `executeAction()`, the only part each concrete form implements.
- **No `if / else` chain:** the intern looks up the form name in an array and calls the creator function at the same position.
- **Memory:** `Intern::makeForm()` returns a form allocated with `new`, or `NULL` for an unknown name. The caller must `delete` it.
