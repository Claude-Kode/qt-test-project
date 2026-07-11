# 会话上下文 #1 总结

## 项目概况

- Qt6.10.1 + MinGW + CMake + Ninja, 在 Windows 上
- 项目路径: `C:\Code\QT-Projects\test-1`
- 源文件: `main.cpp`、`mainwindow.h`、`mainwindow.cpp`、`mainwindow.ui`
- 产出的文档: `Q&A-1.md`、`how2-build.md`

## CMake 基础

- CMake 是构建系统生成器, 不是构建工具
- CMakeLists.txt → cmake 翻译 → build.ninja → ninja 调用 g++ → .exe
- 配置阶段: `cmake -B build`(生成构建文件, 只跑一次或 CMakeLists.txt 改了)
- 构建阶段: `cmake --build build`(实际编译链接, 每次改代码都跑)
- build/ 三大职能: 存编译产物 + 缓存配置 + 存放构建指令

## 构建命令

```powershell
# 配置
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" -B build -G Ninja `
  -DCMAKE_BUILD_TYPE=Debug `
  -DCMAKE_PREFIX_PATH="C:\Qt\6.10.1\mingw_64" `
  -DCMAKE_CXX_COMPILER="C:\Qt\Tools\mingw1310_64\bin\g++.exe" `
  -DCMAKE_MAKE_PROGRAM="C:\Qt\Tools\Ninja\ninja.exe"

# 构建
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" --build build

# 运行
$env:PATH = "C:\Qt\6.10.1\mingw_64\bin;" + $env:PATH
.\build\test-1.exe
```

## Qt 核心概念

- **QApplication**: 后勤总管, 四大职责: 初始化 Qt 框架、对接操作系统消息、处理命令行参数、管理事件循环(`a.exec()`)
- **QWidget**: 所有 UI 控件的祖宗. QMainWindow 继承 QWidget, 额外自带菜单栏/状态栏/工具栏
- **事件循环在 `a.exec()` 里**, 不在 `w.show()` 里. 帧循环用 QTimer 挂回调, 不用 `while(true)`
- **`.ui` 文件**是 XML, 编译时 uic 自动生成 `ui_mainwindow.h`, 运行时 `ui->setupUi(this)` 创建控件
- **前向声明** `namespace Ui { class MainWindow; }` 是因为头文件只用指针不用完整类型, 保持依赖隔离
- **Q_OBJECT** 是信号槽开关, moc 工具为它生成胶水代码
- **QT_BEGIN_NAMESPACE** 默认展开为空, 99% 情况不用管
- **指针 vs 变量**: `Ui::MainWindow *ui` 用指针是因为前向声明时编译器不知道对象大小, 指针固定 8 字节
- **析构函数**: 构造函数里 `new` 了就得在析构函数里 `delete`, 算法题没有 `new` 所以不用写

## 项目架构

- `main.cpp`: 入口, 只启动
- `mainwindow.h`: 窗口类声明, 前向声明 `Ui::MainWindow`, `Q_OBJECT`
- `mainwindow.cpp`: 窗口实现, include `ui_mainwindow.h`, 构造函数 `setupUi(this)`
- `mainwindow.ui`: 界面布局 XML

## VSCode 配置

创建了 `.vscode/c_cpp_properties.json`, 指向 `build/compile_commands.json` 解决头文件报错.
