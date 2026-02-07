---
title: Control Flow
description: Managing program flow with if, switch, and loops.
---

# Control Flow

Nova supports standard control flow structures similar to C and Java.

## If-Else

Standard `if`, `else if`, `else` structure.

```nova
if (score > 90) {
    println("A");
} else if (score > 80) {
    println("B");
} else {
    println("C");
}
```

## Switch

Switch statements support matching on integer values.

```nova
switch (grade) {
    case 1:
        println("First");
        break;
    case 2:
        println("Second");
        break;
    default:
        println("Other");
        break;
}
```

## Loops

### While Loop

```nova
while (count > 0) {
    println(count);
    count = count - 1;
}
```

### For Loop

Standard C-style for loop with initializer, condition, and update.

```nova
for (var int i = 0; i < 10; i = i + 1) {
    println(i);
}
```
