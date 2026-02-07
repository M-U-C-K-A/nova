# Nova Language VS Code Extension

Provides syntax highlighting and language support for the Nova programming language.

## Features

- 🎨 Syntax highlighting for `.nva` files
- 📝 Comment toggling (line and block)
- 🔄 Auto-closing brackets and quotes
- 📐 Proper indentation rules

## Installation

### Method 1: Copy to Extensions Folder

1. Copy the `vscode-extension` folder to:
   - **macOS**: `~/.vscode/extensions/nova-language`
   - **Windows**: `%USERPROFILE%\.vscode\extensions\nova-language`
   - **Linux**: `~/.vscode/extensions/nova-language`

2. Restart VS Code

### Method 2: Install via VSIX

1. Package the extension:
   ```bash
   cd vscode-extension
   npx vsce package
   ```

2. Install the `.vsix` file:
   - Open VS Code
   - Press `Cmd+Shift+P` (Mac) or `Ctrl+Shift+P` (Windows/Linux)
   - Run: "Extensions: Install from VSIX..."
   - Select the generated `.vsix` file

## Supported Syntax

- Keywords: `fn`, `var`, `const`, `if`, `else`, `while`, `for`, `return`, etc.
- Types: `int`, `float`, `bool`, `char`, `string`, `void`
- Constants: `true`, `false`, `null`
- Comments: `//` line comments, `/* */` block comments
- Strings and characters
- Numbers (integers, floats, hex)
