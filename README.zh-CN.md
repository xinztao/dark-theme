# Dark Theme

[English](README.md) | 简体中文

一款 Visual Studio Code 暗色配色主题。界面采用暖调深色背景，所有语法高亮与工作台颜色都围绕主题橙生成；主题本身与语言无关，语义高亮开箱即用，目前对 C/C++ 的语法规则覆盖较为完善，并适配 clangd 等语言服务器。

## 特性

- **暖橙主题色**：函数名、运算符重载等使用 `#FF6A00`；焦点框、光标、活动指示条、按钮、徽标等界面强调色也统一为橙色系；类型 / class / struct / enum 使用金色 `#FFC857`；背景采用暖深色 `#1C1814`。
- **围绕主题色生成的完整调色板**：字符串、数字、关键字、函数、变量、参数、属性、宏、标签、括号层级、Markdown/HTML/CSS、终端 ANSI、Git/Diff、调试等配色全部重新协调。
- **语言无关**：语法配色基于通用 TextMate scope 体系，语义高亮基于 VS Code 标准语义 token 类型，不绑定特定语法扩展。
- **内置语义高亮**：主题文件设置 `"semanticHighlighting": true` 并内置 `semanticTokenColors`，无需在用户 `settings.json` 中额外配置 `editor.semanticTokenColorCustomizations`。
- **完整的界面配色**：300+ 个工作台颜色，覆盖活动栏、侧栏、标题栏、状态栏、标签页、面板、终端、列表、输入框、通知、Git 装饰、Diff、调试等。
- **较完善的 C/C++ 语法覆盖**：补充了转义序列、库/定宽类型、运算符重载名、标签、作用域限定名、属性、成员访问、预处理指令等 scope；后续可继续扩展其他语言。
- **严格合法的 JSON**：主题文件可被 VS Code、`jq` 等严格 JSON 工具解析，并提供零依赖校验脚本。

## 安装与调试

### 本地开发（F5）

1. 用 VS Code 打开本仓库根目录。
2. 按 `F5` 启动 **Extension Development Host**。
3. 在新窗口中执行 **Preferences: Color Theme**，选择 **Dark Theme**。
4. 打开 `test/sample.c` 或 `test/sample.cpp` 查看效果。修改主题 JSON 会实时生效。

### 打包为 VSIX

```bash
npm run package
# 或 npx @vscode/vsce package
code --install-extension xinztao-dark-theme-0.1.0.vsix
```

### 校验主题

```bash
npm run validate
```

校验内容包括：严格 JSON 解析、`package.json` 清单字段、主题文件路径、颜色格式、语义 token 选择器、重名 scope 检查及对比度提示。

## 语义高亮与语言支持

TextMate 语法高亮由 VS Code 内置或语言扩展提供，语义高亮由语言服务器（如 clangd）提供，本主题只负责配色。

- 主题已开启 `semanticHighlighting: true`，当 VS Code 设置 `editor.semanticHighlighting.enabled` 为默认的 `"configuredByTheme"` 时会自动启用语义高亮。
- 安装了提供语义高亮的语言服务器（C/C++ 推荐 **clangd**，`llvm-vs-code-extensions.vscode-clangd`）后无需额外配置即可生效。
- 如需手动控制，可使用设置：

```json
"editor.semanticHighlighting.enabled": true
```

当前 C/C++ 相关的语法 scope 规则已经覆盖常用结构；其他语言的配色会随着通用 scope 规则与语义 token 规则自动生效，后续可在此基础上按需补充语言专属 scope。

## 配色方案

### 语法高亮

| 语义 | 颜色 |
| --- | --- |
| 注释 | `#96897d` |
| 字符串 | `#9ad2c6` |
| `#include` 头文件路径 | `#d6bdff` |
| 转义序列 | `#ff5c4d` |
| 字符串格式化占位符（`%d`、`%s`、`%#x` 等） | `#ff7a5a` |
| 数字 | `#D98FD8` |
| 关键字、`storage.type`、`storage.modifier`、`this`/`self`、`new`/`delete`/cast | `#ff418a` |
| 指针、引用、运算符、`::`、`->`、`.` | `#EDE6DE` |
| 宏、预处理指令、`#` | `#b48cff` |
| 类 / 类型名（class / struct / enum / type） | `#ffc857` |
| C/C++ 基本类型（`int`、`char`、`void`、`double` 等） | `#ffc857` |
| C/C++ 库与定宽类型（`int32_t`、`size_t`、`pthread_t`、`uint8_t` 等） | `#ffc857` |
| 命名空间 | `#c4a882` |
| 普通变量 | `#7aa5dc` |
| 成员变量 / 属性 | `#5ccb7a` |
| 函数参数 | `#b4cce8` |
| 函数名、运算符重载名 | `#ff6a00` |
| 内置函数、枚举成员、attribute / `[[...]]` | `#a8d46a` |
| 标签（label / goto） | `#5ccfe6` |
| 继承类、`virtual` | `#ff9fb0` |
| 括号、花括号、方括号（`()` `{}` `[]`） | `#ce70a1` |
| 其他常量 | `#5ccfe6` |

### 语义高亮（`semanticTokenColors`）

| Token 类型 | 颜色 |
| --- | --- |
| `namespace` | `#C4A882` |
| `class` / `enum` / `struct` / `interface` / `type` | `#FFC857` |
| `typeParameter` | `#5CCFE6` |
| `variable`（默认） | `#7AA5DC` |
| `variable.functionScope`（栈上局部变量） | `#7AA5DC` |
| `variable.static` / `variable.static.functionScope` / `variable.fileScope`（函数内静态变量、文件级 static 全局变量） | `#F0D890` |
| `variable.globalScope`（非 static 全局变量） | `#D18D49` |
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

### 界面与括号层级

- 界面背景：`#14110F`（活动栏 / 标题栏）、`#191512`（侧栏 / 面板 / 终端）、`#1C1814`（编辑器）、`#241F1A`（浮层控件）。
- 状态栏：深橙棕 `#6E2C00`，文本 `#FFF3E8`。
- 主题橙 `#FF6A00`：焦点边框、光标、活动标签下划线、活动栏指示条、进度条、按钮与徽标（橙色底配深色文字保证对比度）。
- 括号配对按层级着色（`editorBracketHighlight.foreground1..6`）：豆沙紫 `#CE70A1`、哑金 `#D9A64C`、雾青 `#5CB2C4`、鼠尾草绿 `#75B563`、陶土橙 `#D6834C`、柔和紫 `#A176D8`。
- 终端 ANSI、Git 装饰、Diff、合并编辑器、调试变量等颜色均按新主题色重新协调；错误保持红色 `#FF5370`，警告为暖橙黄 `#FFB020`。

## 语法规则说明

当前主题额外覆盖以下常用 C/C++ scope（其他语言规则可在此模式下继续补充）：

- `constant.character.escape`：字符串/字符转义序列（朱红 `#ff5c4d`，在淡青绿字符串中非常醒目）
- `constant.other.placeholder`：字符串格式化占位符（珊瑚红 `#ff7a5a`，与转义序列同色系、略浅）
- `string.quoted.other.lt-gt.include`、`string.quoted.double.include`：`#include` 头文件路径（浅薰衣草紫 `#d6bdff`，与 `#include` 指令紫罗兰色 `#b48cff` 同色系浅色搭配）
- `support.type`、`storage.type.integral`、`storage.type.built-in`（排除 primitive）：`int32_t`、`size_t`、`pid_t`、`pthread_t` 等标准与 POSIX 类型（金色 `#ffc857`，与类型名一致）
- `storage.type.built-in.primitive`、`storage.type.primitive`：`int`、`char`、`void`、`double` 等内置基本类型（同样统一为类型金 `#ffc857`）
- `punctuation.section.arguments` / `.block` / `.parameters` / `.parens`、`punctuation.definition.begin/end.bracket`、`storage.modifier.array.bracket.square`：圆括号、花括号、方括号（柔和豆沙紫 `#ce70a1`）；VS Code 的括号配对按层级着色使用 6 个彼此易区分的颜色
- `entity.name.label`、`punctuation.separator.label`：标签、`goto` 目标及标签冒号（青色 `#5ccfe6`）
- `entity.name.operator`：运算符重载名、自定义字面量（函数橙 `#ff6a00`）
- `entity.name.scope-resolution.*`：限定名中的命名空间 / 类型 / 函数名
- `support.other.attribute`：`[[nodiscard]]`、`alignas` 等属性（青柠 `#a8d46a`）
- `entity.name.other.preprocessor.macro`、`punctuation.definition.directive`：预处理宏与 `#`（紫罗兰 `#b48cff`）
- `punctuation.separator.dot-access`、`punctuation.separator.scope-resolution`：成员访问与作用域符号
- `variable.other.member`、`variable.other.object.property`：成员访问统一为属性绿 `#5ccb7a`
- `variable.object`：成员调用中的对象变量（变量蓝 `#7aa5dc`）
- `entity.name.tag.pragma-mark`：`#pragma mark` 名称（青柠色）
- `support.constant.mac-classic`：Mac 经典常量

## 设计细节与注意事项

- 主题文件为严格合法的 JSON，并可运行 `npm run validate` 校验；当前全部语法颜色均通过 WCAG AA 4.5:1 对比度检查。
- Markdown 斜体标点使用独立规则同时设置 `fontStyle` 与前景色，避免同一 scope 的多条规则互相覆盖。
- 语义 token 配色不包含透明度（VS Code 语义 token 配色不支持透明色）。
- TextMate 与语义高亮的命名空间统一使用 `#c4a882`，开启/关闭语义高亮时颜色一致。
- 函数 / 方法使用主题橙 `#FF6A00`，类型 / class / struct / enum 使用金色 `#FFC857`，变量使用蓝色 `#7AA5DC`，形成明显对比。
- 变量按 clangd 语义修饰符区分存储周期：栈上局部变量为 `#7AA5DC`，函数内静态变量与文件级静态变量为浅金色 `#F0D890`（与琥珀色非静态全局变量 `#D18D49` 同属暖色系，且不与紫色宏混淆），非静态全局变量为 `#D18D49`；`test/sample.c` 与 `test/sample.cpp` 中包含对应测试用例。

## 许可证

[BSD 3-Clause](LICENSE) © 2026 Xinz Tao
