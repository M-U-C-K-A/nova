---
title: Log
description: Advanced logging with timestamps and colors.
---

# Logging

The `log` function offers more advanced output capabilities than `print`, including automatic timestamps and color coding which is useful for debugging and system messages.

## Syntax

```nova
log(message, [options...]);
```

## Options

### Date/Time
- `DATE_FULL`: Full date and time.
- `DATE_TIME`: Time only (HH:MM:SS).
- `DATE_TIME_MS`: Time with milliseconds.

### Colors
- `COLOR_RED`
- `COLOR_GREEN`
- `COLOR_BLUE`
- `COLOR_YELLOW`
- `COLOR_RESET`

## Examples

```nova
// Basic logging
log("System starting...");

// Log with timestamp
log("Connecting to database...", DATE_TIME);

// Log with color and timestamp
log("Error: Connection timeout", DATE_TIME, COLOR_RED);
log("Success: Data saved", DATE_TIME, COLOR_GREEN);
```
