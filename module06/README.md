# C++ Module 06 - C++ casts

42 Roma - C++98 exercises about type conversion. Each exercise relies on a specific C++ cast.

| Exercise | Topic | Main cast | Executable |
|---|---|---|---|
| `ex00` | Conversion of scalar types | `static_cast` | `convert` |
| `ex01` | Serialization | `reinterpret_cast` | `serializer` |
| `ex02` | Identify real type | `dynamic_cast` | `identify` |

## Build

Each exercise has its own Makefile. Code is compiled with `c++ -Wall -Wextra -Werror -std=c++98`.

```bash
cd ex00   # or ex01, ex02
make
```

Available rules: `all`, `clean`, `fclean`, `re`.

## ex00 - ScalarConverter

A non-instantiable class with a single static method, `convert`, which takes a C++ literal as a string and prints it as `char`, `int`, `float` and `double`.

```bash
./convert 42.0f
```

```
char: '*'
int: 42
float: 42.0f
double: 42.0
```

How it works:

1. Detect the literal type (`char`, `int`, `float`, `double` or invalid).
2. Convert the string to that type.
3. Convert it explicitly to the other types with `static_cast`.
4. Print `impossible` when a conversion makes no sense or overflows, and `Non displayable` for non-printable characters.

Supported pseudo-literals: `nan`, `+inf`, `-inf`, `nanf`, `+inff`, `-inff`.

Notes:

- A `char` argument is a single non-digit character, passed without quotes.
- Decimal literals need digits on both sides of the dot (`4.0`, not `4.` or `.4`).
- Large `float` and `double` values are printed in scientific notation.

## ex01 - Serializer

A non-instantiable class with two static methods:

- `serialize` turns a `Data *` into a `uintptr_t`;
- `deserialize` turns it back into a `Data *`.

`reinterpret_cast` keeps the address unchanged and only changes how it is interpreted. The test program checks that the resulting pointer equals the original one and refers to the same object.

```bash
./serializer
```

## ex02 - Identify real type

`Base` has only a public virtual destructor; `A`, `B` and `C` publicly inherit from it.

- `generate` randomly creates an `A`, a `B` or a `C` and returns it as a `Base *`.
- `identify(Base *)` uses `dynamic_cast` to a pointer, which returns `NULL` on failure.
- `identify(Base &)` uses `dynamic_cast` to a reference, which throws an exception on failure.

The `<typeinfo>` header is not used.

```bash
./identify
```
