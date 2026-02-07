# Nova Programming Language

Nova est un langage de programmation moderne inspiré du C, avec support POO et garbage collector automatique.

## Caractéristiques

- 🎯 Syntaxe type C avec typage statique
- 🏗️ POO (classes, héritage, interfaces)
- 🗑️ Garbage collector automatique
- 📦 Package manager intégré (à venir)
- 🚀 Compilation vers C puis exécutable natif

## Installation

```bash
cd nova
make
```

## Usage

```bash
# Compiler un programme
./nova compile examples/hello_world.nva

# Compiler et exécuter
./nova run examples/hello_world.nva

# Voir les tokens (debug)
./nova tokens examples/hello_world.nva

# Voir l'AST (debug)
./nova ast examples/hello_world.nva
```

## Syntaxe

### Variables

```nova
var x: int = 42;
var name: string = "Nova";
var pi: float = 3.14;
var enabled: bool = true;
```

### Fonctions

```nova
fn add(int a, int b) -> int {
    return a + b;
}

fn greet() {
    print("Hello!");
}
```

### Conditions

```nova
if (x > 10) {
    print("Grand");
} else {
    print("Petit");
}
```

### Boucles

```nova
while (i < 10) {
    print_int(i);
    i = i + 1;
}

for (var j: int = 0; j < 5; j = j + 1) {
    print_int(j);
}
```

### Classes (à venir)

```nova
class Animal {
    string name;

    fn new(string name) {
        self.name = name;
    }

    fn speak() {
        print("...");
    }
}

class Dog extends Animal {
    fn speak() {
        print("Woof!");
    }
}
```

## Architecture

```
nova/
├── src/
│   ├── lexer.c       # Tokenizer
│   ├── parser.c      # Parser → AST
│   ├── ast.c         # Structures AST
│   └── codegen.c     # Génération C
├── runtime/
│   └── nova_runtime.c # GC et types
├── examples/          # Exemples
├── main.c            # CLI
└── Makefile
```

## Roadmap

- [x] Lexer
- [x] Parser
- [x] Code generator (C)
- [x] Garbage collector (reference counting)
- [ ] Classes et héritage
- [ ] Interfaces
- [ ] Standard library
- [ ] HTTP Server
- [ ] GUI Library
- [ ] Package Manager

## License

MIT
