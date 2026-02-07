---
title: Functions
description: Defining and using functions in Nova.
---

# Functions

Functions are the building blocks of Nova programs. They are defined using the `fn` keyword.

## Definition

Functions must specify return types if they return a value. If they don't return a value, the return type is omitted (void).

```nova
// Function returning an int
fn add(int a, int b) int {
    return a + b;
}

// Void function
fn greet(string name) {
    println("Hello, " + name);
}
```

## The Main Function

Every Nova program must have a `main` function as its entry point.

```nova
fn main() {
    var int result = add(5, 3);
    println(result);
}
```
