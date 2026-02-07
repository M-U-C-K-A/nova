# Nova Language Specification v0.1

## 1. Lexical Structure

### 1.1 Keywords
```
fn, var, const, if, else, while, for, return, break, continue,
class, extends, implements, interface, new, self, super,
import, export, public, private, static,
int, float, bool, char, string, void, true, false, null
```

### 1.2 Operators
```
+  -  *  /  %           // Arithmetic
== != < <= > >=         // Comparison
&& ||  !                // Logical
& | ^ ~                 // Bitwise
=  += -= *= /=          // Assignment
++ --                   // Increment/Decrement
-> =>                   // Arrow operators
```

### 1.3 Delimiters
```
( ) { } [ ] ; : , . ?
```

## 2. Types

### 2.1 Primitive Types
| Type   | Size    | Description          |
|--------|---------|----------------------|
| int    | 64-bit  | Signed integer       |
| float  | 64-bit  | Double precision     |
| bool   | 1 byte  | true/false           |
| char   | 1 byte  | Single character     |
| string | Ref     | UTF-8 string         |

### 2.2 Composite Types
- Arrays: `int[]`, `string[]`
- Nullable: `int?`, `string?`
- Classes: User-defined

## 3. Declarations

### 3.1 Variables
```nova
var name: type = value;
const PI: float = 3.14159;
var x = 42;  // Type inference
```

### 3.2 Functions
```nova
fn name(type param1, type param2) -> return_type {
    // body
}
```

### 3.3 Classes
```nova
class ClassName extends Parent implements Interface {
    // fields
    type fieldName;

    // constructor
    fn new(params) { }

    // methods
    fn methodName() -> type { }
}
```

## 4. Statements

### 4.1 Expression Statement
```nova
expression;
```

### 4.2 If Statement
```nova
if (condition) {
    // then
} else if (condition2) {
    // else if
} else {
    // else
}
```

### 4.3 While Loop
```nova
while (condition) {
    // body
}
```

### 4.4 For Loop
```nova
for (init; condition; update) {
    // body
}
```

### 4.5 Return Statement
```nova
return value;
return;
```

## 5. Expressions

### 5.1 Precedence (highest to lowest)
1. Primary: literals, identifiers, `(expr)`
2. Call/Member: `f()`, `obj.field`
3. Unary: `-x`, `!x`, `++x`
4. Multiplicative: `*`, `/`, `%`
5. Additive: `+`, `-`
6. Comparison: `<`, `<=`, `>`, `>=`
7. Equality: `==`, `!=`
8. Logical AND: `&&`
9. Logical OR: `||`
10. Assignment: `=`, `+=`, etc.

## 6. Memory Management

Nova uses automatic reference counting with cycle detection.

### 6.1 Allocation
Objects are allocated with `new`:
```nova
var obj = new ClassName(args);
```

### 6.2 Deallocation
Objects are automatically freed when no longer referenced.

## 7. Modules

### 7.1 Import
```nova
import std.io;
import std.http.server;
```

### 7.2 Export
```nova
export fn publicFunction() { }
```
