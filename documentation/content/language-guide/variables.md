---
title: Variables
description: How to declare and use variables in Nova.
---

# Variables and Types

Variables are declared using the `var` keyword followed by the type and name. Nova is statically typed, meaning the type of a variable is fixed at compile time.

## Basic Types

- `int`: 64-bit integer.
- `float`: Double-precision floating point.
- `bool`: Boolean (`true` or `false`).
- `string`: Immutable string of characters.
- `char`: Single 8-bit character.

## Declaration

```nova
// Explicit typing
var int x = 10;
var float pi = 3.14159;
var bool active = true;
var string name = "Nova";
```

Variables can also be declared without initialization (default value is 0, false, or null).

## Constants

(Coming soon) - Currently all variables are mutable.
