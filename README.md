# Dark Theme

English | [简体中文](README.zh-CN.md)

A dark color theme for Visual Studio Code built from scratch. It uses a warm dark UI, and all syntax colors and workbench colors are coordinated around an orange accent (`#FF6A00`). The theme itself is language-agnostic, ships with semantic highlighting enabled by default, and currently provides thorough syntax rules for C/C++, working well with language servers such as clangd.

## Features

- **Warm orange accent**: function names, overloaded operators, etc. use `#FF6A00`; focus borders, cursor, active indicator bars, buttons, and badges share the same orange family; types / classes / structs / enums use gold `#FFC857`; the editor uses a warm dark background `#1C1814`.
- **Complete palette built around the accent**: strings, numbers, keywords, functions, variables, parameters, properties, macros, labels, bracket levels, Markdown/HTML/CSS, terminal ANSI, Git/Diff, debugging, and more have all been re-coordinated.
- **Language-agnostic**: syntax colors are based on the common TextMate scope model, and semantic highlighting uses the standard VS Code semantic token types, without binding to a specific syntax extension.
- **Built-in semantic highlighting**: the theme sets `"semanticHighlighting": true` and includes `semanticTokenColors`, so no `editor.semanticTokenColorCustomizations` entry is needed in the user's `settings.json`.
- **Complete UI colors**: 300+ workbench colors covering activity bar, side bar, title bar, status bar, tabs, panel, terminal, lists, inputs, notifications, Git decorations, diff editor, debugging, etc.
- **Thorough C/C++ syntax coverage**: added scopes for escape sequences, library/fixed-width types, operator overload names, labels, scope-resolution names, attributes, member access, preprocessor directives and more; additional languages can be extended on the same basis.
- **Strictly valid JSON**: the theme file can be parsed by VS Code, `jq`, and other strict JSON tools, with a zero-dependency validation script included.

## Installation and Debugging

### Local development (F5)

1. Open this repository root in VS Code.
2. Press `F5` to launch the **Extension Development Host**.
3. In the new window, run **Preferences: Color Theme** and choose **Dark Theme**.
4. Open `test/sample.c` or `test/sample.cpp` to preview the result. Changes to the theme JSON take effect immediately.

### Package as VSIX

```bash
npm run package
# or npx @vscode/vsce package
code --install-extension xinztao-dark-theme-0.1.0.vsix
```

### Validate the theme

```bash
npm run validate
```

The validation covers strict JSON parsing, `package.json` manifest fields, theme file path, color formats, semantic token selectors, duplicate scope checks, and contrast warnings.

## Semantic Highlighting and Language Support

TextMate syntax highlighting is provided by VS Code or language extensions, while semantic highlighting is provided by a language server (such as clangd). The theme only supplies the colors.

- The theme enables `semanticHighlighting: true`, so semantic highlighting is turned on automatically when VS Code's `editor.semanticHighlighting.enabled` is set to the default `"configuredByTheme"`.
- Once a language server that provides semantic highlighting is installed (for C/C++, **clangd** — `llvm-vs-code-extensions.vscode-clangd` — is recommended), it works without extra configuration.
- For manual control, use this setting:

```json
"editor.semanticHighlighting.enabled": true
```

The current C/C++-related syntax scope rules cover common constructs. Other languages are colored automatically through the generic scope rules and semantic token rules, and language-specific scopes can be added as needed.

## Color Palette

### Syntax Highlighting

| Semantic | Color |
| --- | --- |
| Comment | `#96897d` |
| String | `#9ad2c6` |
| `#include` header path | `#d6bdff` |
| Escape sequence | `#ff5c4d` |
| String format placeholder (`%d`, `%s`, `%#x`, etc.) | `#ff7a5a` |
| Number | `#D98FD8` |
| Keyword, `storage.type`, `storage.modifier`, `this`/`self`, `new`/`delete`/cast | `#ff418a` |
| Pointers, references, operators, `::`, `->`, `.` | `#EDE6DE` |
| Macro, preprocessor directive, `#` | `#b48cff` |
| Class / type name (class / struct / enum / type) | `#ffc857` |
| C/C++ primitive types (`int`, `char`, `void`, `double`, etc.) | `#ffc857` |
| C/C++ library and fixed-width types (`int32_t`, `size_t`, `pthread_t`, `uint8_t`, etc.) | `#ffc857` |
| Namespace | `#c4a882` |
| Regular variable | `#7aa5dc` |
| Member variable / property | `#5ccb7a` |
| Function parameter | `#b4cce8` |
| Function name, operator overload name | `#ff6a00` |
| Built-in function, enum member, attribute / `[[...]]` | `#a8d46a` |
| Label (label / goto) | `#5ccfe6` |
| Inherited class, `virtual` | `#ff9fb0` |
| Brackets, braces, square brackets (`()` `{}` `[]`) | `#ce70a1` |
| Other constants | `#5ccfe6` |

### Semantic Highlighting (`semanticTokenColors`)

| Token type | Color |
| --- | --- |
| `namespace` | `#C4A882` |
| `class` / `enum` / `struct` / `interface` / `type` | `#FFC857` |
| `typeParameter` | `#5CCFE6` |
| `variable` (default) | `#7AA5DC` |
| `variable.functionScope` (stack local variable) | `#7AA5DC` |
| `variable.static` / `variable.static.functionScope` / `variable.fileScope` (function-local static variables, file-scope static globals) | `#F0D890` |
| `variable.globalScope` (non-static global variable) | `#D18D49` |
| `parameter` | `#B4CCE8` |
| `property` | `#5CCB7A` |
| `function` / `method` | `#FF6A00` |
| `enumMember` | `#A8D46A` |
| `macro` | `#B48CFF` |
| `label` | `#5CCFE6` |
| `keyword` / `modifier` | `#FF418A` |
| `operator` | `#EDE6DE` |
| `comment` | `#96897D` |
| `string` / `regexp` | `#9AD2C6` |
| `number` | `#D98FD8` |
| `decorator` / `event` | `#A8D46A` |

### UI and Bracket Levels

- UI backgrounds: `#14110F` (activity bar / title bar), `#191512` (side bar / panel / terminal), `#1C1814` (editor), `#241F1A` (floating widgets).
- Status bar: deep orange-brown `#6E2C00` with `#FFF3E8` text.
- Accent orange `#FF6A00`: focus borders, cursor, active tab underline, activity bar indicator, progress bar, buttons and badges (dark text on orange for contrast).
- Bracket pair colorization by nesting level (`editorBracketHighlight.foreground1..6`): dusty rose `#CE70A1`, muted gold `#D9A64C`, misty teal `#5CB2C4`, sage green `#75B563`, terracotta `#D6834C`, soft violet `#A176D8`.
- Terminal ANSI, Git decorations, diff, merge editor, and debug variables have also been re-coordinated; errors stay red `#FF5370` and warnings use warm amber `#FFB020`.

## Syntax Rules

In addition to the generic rules, the theme covers the following common C/C++ scopes (other languages can be extended in the same way):

- `constant.character.escape`: string/character escape sequences (vermilion `#ff5c4d`, very prominent inside the pale mint string color)
- `constant.other.placeholder`: string format placeholders (coral `#ff7a5a`, same family as escapes, slightly lighter)
- `string.quoted.other.lt-gt.include`, `string.quoted.double.include`: `#include` header paths (pale lavender `#d6bdff`, a lighter companion to the violet `#b48cff` preprocessor directive color)
- `support.type`, `storage.type.integral`, `storage.type.built-in` (excluding primitive): standard and POSIX types such as `int32_t`, `size_t`, `pid_t`, `pthread_t` (gold `#ffc857`, consistent with type names)
- `storage.type.built-in.primitive`, `storage.type.primitive`: built-in primitive types such as `int`, `char`, `void`, `double` (also gold `#ffc857`)
- `punctuation.section.arguments` / `.block` / `.parameters` / `.parens`, `punctuation.definition.begin/end.bracket`, `storage.modifier.array.bracket.square`: parentheses, braces, and square brackets (soft dusty rose `#ce70a1`); VS Code bracket pair colorization uses 6 easily distinguishable colors by level
- `entity.name.label`, `punctuation.separator.label`: labels, `goto` targets, and the label colon (cyan `#5ccfe6`)
- `entity.name.operator`: operator overload names and user-defined literals (function orange `#ff6a00`)
- `entity.name.scope-resolution.*`: namespaces / types / functions in qualified names
- `support.other.attribute`: attributes such as `[[nodiscard]]` and `alignas` (lime `#a8d46a`)
- `entity.name.other.preprocessor.macro`, `punctuation.definition.directive`: preprocessor macros and `#` (violet `#b48cff`)
- `punctuation.separator.dot-access`, `punctuation.separator.scope-resolution`: member access and scope operators
- `variable.other.member`, `variable.other.object.property`: member access unified as property green `#5ccb7a`
- `variable.object`: object variables in member calls (variable blue `#7aa5dc`)
- `entity.name.tag.pragma-mark`: `#pragma mark` names (lime)
- `support.constant.mac-classic`: Mac classic constants

## Design Notes

- The theme file is strictly valid JSON and can be checked with `npm run validate`; all syntax colors currently pass the WCAG AA 4.5:1 contrast check.
- Markdown italic punctuation uses its own rule that sets both `fontStyle` and foreground, avoiding multiple rules overriding each other on the same scope.
- Semantic token colors do not include transparency (VS Code does not support transparent colors for semantic tokens).
- TextMate and semantic namespace colors are unified at `#c4a882`, so the color stays consistent whether semantic highlighting is on or off.
- Functions / methods use the accent orange `#FF6A00`, types / classes / structs / enums use gold `#FFC857`, and variables use blue `#7AA5DC`, providing clear contrast.
- Variables are further distinguished by clangd semantic modifiers: stack local variables use `#7AA5DC`, function-local static variables and file-scope static variables use pale gold `#F0D890` (a warm companion to the amber non-static global color `#D18D49`, which avoids confusion with violet macros), and non-static global variables use `#D18D49`; corresponding test cases are included in `test/sample.c` and `test/sample.cpp`.

## License

[BSD 3-Clause](LICENSE) © 2026 Xinz Tao
