# Getting Started with Nova

## Installation

### Prerequisites
- A C compiler (GCC or Clang)
- Make

### Build from Source

```bash
cd /path/to/nova
make
```

This creates the `nova` executable.

## Your First Program

Create a file `hello.nova`:

```nova
fn main() {
    print_int(42);

    var message: string = "Hello, Nova!";
    println(message);
}
```

Compile and run:

```bash
./nova run hello.nova
```

## Language Basics

### Variables

```nova
// Explicit type
var age: int = 25;
var name: string = "Alice";

// Constants
const PI: float = 3.14159;
```

### Functions

```nova
fn add(int a, int b) -> int {
    return a + b;
}

fn greet(string name) {
    println(name);
}

fn main() {
    var result = add(5, 3);
    print_int(result);
    greet("World");
}
```

### Control Flow

```nova
// If-else
if (age >= 18) {
    println("Adult");
} else {
    println("Minor");
}

// While loop
var i: int = 0;
while (i < 5) {
    print_int(i);
    i = i + 1;
}

// For loop
for (var j: int = 0; j < 10; j = j + 1) {
    print_int(j);
}
```

## Built-in Functions

| Function | Description |
|----------|-------------|
| `print(string)` | Print string |
| `println(string)` | Print string with newline |
| `print_int(int)` | Print integer |
| `print_float(float)` | Print float |
| `print_bool(bool)` | Print boolean |
| `input(string)` | Read line from stdin |

## Next Steps

- Check out the examples in `examples/`
- Read the language specification in `docs/language-spec.md`
- Explore the standard library (coming soon)
