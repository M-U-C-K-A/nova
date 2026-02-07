---
title: Arrays
description: Working with arrays in Nova.
---

# Arrays

Nova supports arrays for storing collections of data.

## Declaration

Arrays are typically fixed-size or pointers depending on usage.

```nova
// Array declaration
var int[5] numbers = [1, 2, 3, 4, 5];
```

## Accessing Elements

Elements are accessed using 0-based indexing.

```nova
var int first = numbers[0];
numbers[1] = 10;
```

## Iterating

You can iterate over arrays using a standard `for` loop.

```nova
for (var int i = 0; i < 5; i = i + 1) {
    println(numbers[i]);
}
```
