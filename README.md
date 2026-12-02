# OOP-BIGHW-SHYqwq

面向对象程序设计课程大作业（BigHW）源代码仓库。

- 课程：面向对象程序设计
- 环境：Visual Studio 2026 / PlatformToolset v145 / C++20
- 平台：x64、x86；Debug、Release

## 目录结构

```text
BigHW/                  VS2026 解决方案（提交内容）
    BigHW.slnx
    90-01-b1/           上学期作业：汉诺塔
    90-01-b2/           上学期作业：彩球游戏
    90-02-b1/           项目示例（hello_world）
    test-cct/           cmd_console_tools 测试
    my_ping/            hw1：ping 参数分析
    test_args_analyse_tools/  hw1：class_aat 测试
    12-b10-bmp/         hw2：bmp 图像读取与图形显示
    test_readcfg/       hw3：读配置文件的工具集（class_cft + 测试主程序 + 配置样例）
    common/             公共源文件
    include/            公共头文件
Version-info/           每次作业老师下发的题目 PDF
README.md
.gitignore
```

## 项目一览

| 项目 | 内容 |
|---|---|
| `90-01-b1` | 汉诺塔 |
| `90-01-b2` | 彩球游戏 |
| `90-02-b1` | 项目示例 |
| `test-cct` | `cmd_console_tools` 系列函数测试 |
| `common` / `include` | 公共源文件/头文件，仅查看，不单独生成 |
| `my_ping` | 综合题 1：ping 命令参数分析（hw1） |
| `test_args_analyse_tools` | `class_aat` 工具集测试（hw1） |
| `12-b10-bmp` | 综合题 2：bmp 图像格式读取与图形显示（hw2，README 只要求 x86 编译通过） |
| `test_readcfg` | 综合题 3：读配置文件的工具集（hw3，class_cft，要求 x64 Debug 通过） |

## 构建

1. 用 VS2026 打开 `BigHW\BigHW.slnx`。
2. 在“解决方案 → 属性”中取消 `common`、`include` 在 Debug/Release、x64/x86 下的“生成”。
3. 重新生成解决方案；不要单独生成 `common` / `include`（它们没有 `main`）。

也可以逐个项目构建：

```powershell
msbuild BigHW\BigHW.slnx /t:my_ping /p:Configuration=Debug /p:Platform=x64
```

## 版本

| 标签 | 内容 | 作业 PDF |
|---|---|---|
| `hw0` | 汉诺塔、彩球游戏、cmd 工具集 | [hw0.pdf](Version-info/hw0.pdf) |
| `hw1` | `class_aat` 工具集、my_ping、test_args_analyse_tools | [hw1.pdf](Version-info/hw1.pdf) |
| `hw2` | `12-b10-bmp`：bmp 读取（1/4/8/24/32 位）+ 旋转/镜像/偏移显示 | [hw2.pdf](Version-info/hw2.pdf) |
| `hw3` | `test_readcfg`：配置文件工具集（组/项解析、行长度限制、6 种数据类型取值） | [hw3.pdf](Version-info/hw3.pdf) |

## Version-info

`Version-info/` 保存每次作业老师下发的 PDF，文件名与作业编号一致：

- `hw0-hanoi.pdf` —— 前置作业汉诺塔
- `hw0-color_linez.pdf` —— 前置作业彩球游戏
- `hw0.pdf`
- `hw1.pdf`
- `hw2.pdf`
- 后续作业按 `hwN.pdf` 追加

该目录只用于存档题目，不参与编译。

## 编码与规范

- 源文件 `*.h` / `*.cpp` 使用 GBK（代码页 936）编码，换行为 CRLF。
- 公共文件只保留一份：头文件在 `include/`，源文件在 `common/`。
- 不使用全局变量、STL 容器、`scanf`/`printf`、`goto`；hw1 按 PDF 要求允许 `std::string`，
  hw3 起按 PDF 要求允许 `std::string` 与 `std::vector`（其它 STL 容器仍不允许）。
- 提交前删除 `.vs`、`x64`、`Debug`、`Release` 等本地产物。
