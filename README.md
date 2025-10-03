# SIGMA Language
[![Language](https://img.shields.io/badge/language-C-orange.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Version](https://img.shields.io/badge/version-0.5.0-blue.svg)](VERSION)
[![Build](https://img.shields.io/badge/build-passing-brightgreen.svg)](Makefile)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

> This project was heavily inspired by [Tsoding's video](https://www.youtube.com/watch?v=pz3UgkyhgXk) on building a custom programming language with Flex and Bison. It wouldn't be possible without him.

SIGMA is a simple, imperative programming language built with Flex and Bison. It supports integer arithmetic, basic I/O, variables, and more. It's designed for educational purposes to demonstrate the principles of compiler construction.

## Features

*   **Variables**: Declare integer variables with the `alpha` keyword.
*   **Arithmetic**: Supports `+`, `-`, `*`, `/` and unary minus.
*   **I/O**: Print values to the console using the `rizz` keyword.
*   **Boolean Logic**: Uses `noCap` (true) and `cap` (false).
*   **Control Flow**: `sus` (if-else) and `bussin` (while) statements.
*   **Functions**: Define functions with the `vibes` keyword.
*   **Arrays**: Support for one-dimensional arrays.
*   **Classes**: Simple object-oriented programming with `squad` for classes.
*   **Comments**: Single-line comments with `~`.
*   **Brainrot Features**: Special keywords inspired by Italian memes.

## Getting Started

### Prerequisites

*   `gcc`
*   `flex`
*   `bison`
*   `make`

### Building

To build the SIGMA interpreter, run the following command:

```bash
make
```

This will create the `sigma` executable in the root directory.

### Running

You can run a SIGMA program from a file:

```bash
./sigma examples/showcase.sigma
```

Or you can enter an interactive mode by running `sigma` without any arguments:

```bash
./sigma
```

## Syntax Quick Reference

| Keyword     | Purpose                 | Example                               |
|-------------|-------------------------|---------------------------------------|
| `alpha`     | Declare a variable      | `alpha x = 10;`                       |
| `rizz`      | Print a value           | `rizz x;`                             |
| `noCap`     | Boolean true (1)        | `alpha flag = noCap;`                 |
| `cap`       | Boolean false (0)       | `alpha done = cap;`                   |
| `sus`       | If statement            | `sus (x > 0) { rizz x; }`              |
| `bussin`    | While loop              | `bussin (x < 10) { ... }`             |
| `vibes`     | Function declaration    | `vibes myFunction(a, b) { ... }`      |
| `squad`     | Class declaration       | `squad MyClass { ... }`               |
| `dizz`      | `this` keyword          | `dizz.myVar = 10;`                    |
| `~`         | Single-line comment     | `~ This is a comment`                 |

### Brainrot Keywords

SIGMA includes some special keywords inspired by Italian memes:

| Keyword      | Value | Description                               |
|--------------|-------|-------------------------------------------|
| `tralalero`  | 999   | The shark with Nike shoes (ultimate swag) |
| `bombardiro` | 747   | The bomber plane crocodile (raw power)    |
| `lirili`     | 42    | The cactus elephant with flippers (wisdom)|
| `patapim`    | 0     | Reset everything to zero                  |

## Example

Here's a simple program that demonstrates some of the features of SIGMA:

```sigma
~ SIGMA - Complete Features Showcase
~ Demonstrating conditionals, loops, functions, arrays, and OOP

~ ===== CLASSES AND OBJECTS =====

squad Counter {
    alpha count;
    
    vibes init(start) {
        dizz.count = start;
    }
    
    vibes increment() {
        dizz.count = dizz.count + 1;
        return dizz.count;
    }
}

alpha counter = Counter(0);
rizz counter.increment();
rizz counter.increment();

~ ===== FUNCTIONS =====

vibes power(base, exp) {
    sus (exp == 0) {
        return 1;
    } else {
        return base * power(base, exp - 1);
    }
}

rizz power(2, 3); ~ Outputs: 8

~ ===== ARRAY DEMO =====

alpha squares[5];
alpha i = 0;
bussin (i < 5) {
    squares[i] = i * i;
    alpha i = i + 1;
}

rizz squares[4];  ~ Outputs: 16
```

For more examples, see the `examples/` directory.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
