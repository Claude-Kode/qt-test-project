# Qt + CMake 入门 Q&A 集 #1

> 覆盖范围: 构建工具链 / CMakeLists.txt / build 目录 / Qt 项目架构 / QApplication / QMainWindow / 前向声明与命名空间 / Q_OBJECT / 指针与析构

---

## 1. 构建工具家族

**Q: make 是啥, Makefile 是啥, CMake 又是啥?**

- `make`: 最经典的构建工具(1976 年诞生), 读取规则文件, 根据依赖关系和时间戳做增量编译.
- `Makefile`: `make` 读的规则文件, 里面写着"目标 : 依赖 \n\t构建命令". 手写痛苦, 跨平台不兼容.
- `CMake`: 不是构建工具, 是**构建系统的生成器**. 写一份 `CMakeLists.txt`, CMake 生成对应平台的构建文件(Makefile / .sln / build.ninja), 再由 make / msbuild / ninja 实际编译.

```
CMakeLists.txt(你写的)
      │ cmake 命令
      ▼
  Makefile / build.ninja(自动生成)
      │ make / ninja 命令
      ▼
  test-1.exe(最终产物)
```

**Q: 构建工具什么时候被调用? 不是只有第一次生成 exe 才会用吗?**

每次改代码后重新编译都会调用. 第一次全量编译, 之后增量编译(只重编改过的文件). 调用方式:
- 命令行: `cmake --build build`(内部调用 ninja/make)
- IDE: 点"构建"按钮, 背后执行同样命令

**Q: CMake 什么时候被调用?**

分两个阶段:
1. **配置阶段**(只跑一次, 或 CMakeLists.txt 改了): `cmake -B build` — 探测环境, 生成构建文件.
2. **构建阶段**(每次改代码都跑): `cmake --build build` — 调 ninja/make 实际编译.

**Q: 从 0 到 1 编写一个项目经过哪些阶段?**

1. 写代码(.h / .cpp / .ui)
2. 写 CMakeLists.txt(告诉构建系统怎么编译)
3. 配置 → `cmake -B build`
4. 构建 → `cmake --build build`
5. 运行

不需要全写完再写 CMake, 哪怕只有一个 `main.cpp` 也可以先写个最简版本, 边开发边编译验证.

---

## 2. CMakeLists.txt 逐行解读

**Q: `cmake_minimum_required(VERSION 3.16)` 是干啥?**

声明最低 CMake 版本. 低于 3.16 的 CMake 直接拒绝执行.

**Q: `project(test-1 VERSION 0.1 LANGUAGES CXX)` 在定义什么?**

三件事:
1. 给项目起名 `test-1`, 存入 `PROJECT_NAME` 变量
2. 初始化一堆内置变量: `PROJECT_VERSION`(0.1), `PROJECT_VERSION_MAJOR`(0), `PROJECT_VERSION_MINOR`(1), `PROJECT_SOURCE_DIR`, `PROJECT_BINARY_DIR`
3. 作为分界线 — `project()` 之前只能做基本设置(C++ 标准等), 之后才能调 `find_package`、`add_executable`

**Q: `set(CMAKE_AUTOUIC ON)` 这些是啥?**

Qt 三道自动化, CMake 自动调用 Qt 的三个私有工具:
- `AUTOUIC`: `.ui` 文件 → C++ 头文件(`ui_*.h`)
- `AUTOMOC`: 带 `Q_OBJECT` 宏的头文件 → 信号槽胶水代码(`moc_*.cpp`)
- `AUTORCC`: `.qrc` 资源文件 → 编译进二进制

**Q: `find_package` 那两行在干啥?**

```cmake
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
```

- 第一行: 优先找 Qt6, 没有就找 Qt5, 必须有 Widgets 模块. 找到后 `QT_VERSION_MAJOR` 自动填值(6 或 5).
- 第二行: 用找到的版本号拼出 `Qt5::Widgets` 或 `Qt6::Widgets`, 加载对应的库.

**Q: `PROJECT_SOURCES` 变量是干嘛的?**

登记所有要编译的源文件. 新增 `.cpp`/`.h`/`.ui` 就要往这里加. **Qt Creator 不直接读这个来拼文件树**, 它读 `build.ninja` 或 `compile_commands.json` 反向推出项目结构.

**Q: `qt_add_executable` vs `add_executable`?**

- `add_executable`: 通用 CMake 命令, 把源文件绑定为可执行目标.
- `qt_add_executable`: Qt6 增强版, 内部多做了 Android/iOS 平台适配, 官方推荐 Qt6 项目用它.
- `MANUAL_FINALIZATION` 表示手动调 `qt_finalize_executable` 收尾(见文件末尾).

**Q: 文件中所有变量一览?**

| 变量 | 来源 | 含义 |
|------|------|------|
| `CMAKE_AUTOUIC` | 自己设 `ON` | 自动把 `.ui` 转为 C++ 头文件 |
| `CMAKE_AUTOMOC` | 自己设 `ON` | 自动为 `Q_OBJECT` 类生成信号槽代码 |
| `CMAKE_AUTORCC` | 自己设 `ON` | 自动编译 `.qrc` 资源文件 |
| `CMAKE_CXX_STANDARD` | 自己设 `17` | 用 C++17 |
| `CMAKE_CXX_STANDARD_REQUIRED` | 自己设 `ON` | 不支持 C++17 就报错 |
| `QT_VERSION_MAJOR` | `find_package` 填的 | Qt 大版本号, 6 或 5 |
| `QT_VERSION` | `find_package` 填的 | Qt 完整版本, 如 `6.10.1` |
| `PROJECT_SOURCES` | 自己设的 | 所有源文件列表 |
| `PROJECT_VERSION` | `project()` 给的 | 版本号 `0.1` |
| `PROJECT_VERSION_MAJOR` | `project()` 给的 | 大版本 `0` |
| `PROJECT_VERSION_MINOR` | `project()` 给的 | 小版本 `1` |
| `BUNDLE_ID_OPTION` | 自己设(条件赋值) | macOS Bundle ID, Qt < 6.1 时需手动补 |
| `CMAKE_INSTALL_LIBDIR` | `include(GNUInstallDirs)` 给的 | 库安装路径(`lib`) |
| `CMAKE_INSTALL_BINDIR` | `include(GNUInstallDirs)` 给的 | 可执行文件安装路径(`bin`) |
| `CMAKE_CURRENT_SOURCE_DIR` | CMake 内置 | 当前 CMakeLists.txt 所在目录 |

**Q: CMakeLists.txt 只能放在根目录吗?**

不. 可放在任意子目录, 通过 `add_subdirectory(src)` 挂到根 CMakeLists.txt 下. 只有根的 CMakeLists.txt 需要 `project()` 和 `cmake_minimum_required`.

---

## 3. build 目录详解

**Q: build/ 目录的三大职能是什么?**

1. **保存编译产物** — `.cpp` → `.obj` → `.exe`, 以及 uic 生成的 `ui_*.h`、moc 生成的 `moc_*.cpp`
2. **缓存配置信息** — 编译器在哪、Qt 在哪、编译选项, 写进 `CMakeCache.txt`, 下次不用重探测
3. **存放构建指令** — `build.ninja` 记录每个文件怎么编译、按什么顺序、链接哪些库

**Q: build/ 目录从大到小的架构?**

```
build/                                           ← 第一层: 构建根目录
│
├── CMakeCache.txt                               ← 配置快照
├── build.ninja                                  ← 构建指令书
├── compile_commands.json                        ← IDE 用的编译数据库
├── cmake_install.cmake                          ← 安装规则
│
├── CMakeFiles/                                  ← 第二层: cmake 内部工作区
│   ├── 3.30.5/                                  ←   编译器探测结果
│   ├── rules.ninja                              ←   编译模式定义
│   ├── TargetDirectories.txt                    ←   目标目录记录
│   ├── clean_additional.cmake                   ←   清理规则
│   └── test-1_autogen.dir/                      ←   AUTOMOC/AUTOUIC 元数据
│
├── .cmake/api/v1/reply/                         ← CMake File API(给 IDE 读)
├── .qt/                                         ← Qt 部署脚本
│
└── Desktop_Qt_6_10_1_MinGW_64_bit-Debug/        ← 实际构建输出目录
    ├── test-1.exe                               ←   最终产物
    ├── CMakeFiles/test-1.dir/                   ←   中间产物(.obj)
    ├── test-1_autogen/                          ←   Qt 自动生成文件
    │   └── include/
    │       ├── ui_mainwindow.h                  ←   .ui → C++ 头文件
    │       └── moc_mainwindow.cpp               ←   Q_OBJECT → 胶水代码
    └── .qtc_clangd/                             ←   clangd 索引缓存
```

**Q: build/ 各关键文件的生成者和作用?**

| 文件 | 生成者 | 作用 | 删了会怎样 |
|------|--------|------|-----------|
| `CMakeCache.txt` | cmake | 保存探测到的所有设置 | 下次 cmake 重新探测 |
| `build.ninja` | cmake | 构建指令文件, ninja 读它 | 无法构建, 必须重 cmake |
| `compile_commands.json` | cmake | 每条编译命令的完整参数, IDE 用 | IDE 代码提示变差 |
| `cmake_install.cmake` | cmake | `cmake --install` 的拷贝规则 | 无法安装 |
| `test-1.exe` | ninja | **最终可执行文件** | 重新构建即可 |
| `ui_mainwindow.h` | uic 工具 | `.ui` 转成的 C++ 头文件 | 重新构建自动生成 |
| `moc_mainwindow.cpp` | moc 工具 | `Q_OBJECT` 的胶水代码 | 重新构建自动生成 |

---

## 4. Qt 项目文件架构

**Q: 当前项目每个文件的职能?**

| 文件 | 职能 | 属于 |
|------|------|------|
| `main.cpp` | 程序入口, 只负责启动 Qt 引擎和主窗口 | 源代码 |
| `mainwindow.h` | 主窗口类声明, 描述有哪些接口 | 源代码 |
| `mainwindow.cpp` | 主窗口类实现, 描述具体行为 | 源代码 |
| `mainwindow.ui` | 界面布局 XML(Qt Designer 画出), 描述窗口长什么样 | 界面 |
| `CMakeLists.txt` | 构建规则, 回答"编哪些文件, 链哪些库, 生成什么" | 构建 |
| `.gitignore` | 告诉 git 哪些不纳入版本管理 | 版本管理 |
| `.qtcreator/` | Qt Creator IDE 自身配置, 与编译无关 | IDE 配置 |
| `knowledge.md` | 学习笔记, 与编译无关 | 个人笔记 |

**Q: 三个源文件的代码分工?**

```cpp
// main.cpp — 程序入口(启动器)
QApplication a(argc, argv);   // 初始化 Qt 引擎
MainWindow w;                  // 创建主窗口
w.show();                      // 显示
return a.exec();               // 进入事件循环(阻塞等待用户操作)
```

```cpp
// mainwindow.h — 声明窗口类
class MainWindow : public QMainWindow {
    Q_OBJECT                    // 信号槽机制开关
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    Ui::MainWindow *ui;         // 指向 .ui 生成的界面对象
};
```

```cpp
// mainwindow.cpp — 实现窗口行为
MainWindow::MainWindow(QWidget *parent)
    : ui(new Ui::MainWindow)    // 创建界面对象
{
    ui->setupUi(this);          // 把 .ui 设计的控件装到 this 窗口上
}
```

**Q: 成品 Qt 项目的标准目录架构?**

```
MyApp/
├── CMakeLists.txt              # 根构建文件
├── src/                        # 所有源代码
│   ├── main.cpp                #   入口
│   ├── app/                    #   主窗口(外壳)
│   ├── widgets/                #   自定义控件(积木)
│   ├── models/                 #   数据模型(MVC 中的 M)
│   ├── services/               #   业务逻辑(网络/数据库)
│   └── utils/                  #   通用工具
├── ui/                         # .ui 文件
├── resources/                  # 资源(图标/QSS/翻译)
├── tests/                      # 测试
├── libs/                       # 第三方库
├── build/                      # 构建输出(不入 git)
├── docs/                       # 文档
├── scripts/                    # 脚本
└── packaging/                  # 打包分发
```

---

## 5. QApplication

**Q: QApplication 总体是干啥的?**

QApplication 是 Qt 的后勤总管. 不管窗口长什么样, 但没它一切窗口无法工作. 四大职责:
1. **初始化 Qt 框架** — 字体引擎、样式系统、颜色主题、剪贴板、拖放、会话管理
2. **连接操作系统** — 把 OS 原生消息(如 Windows `MSG`)翻译成 Qt 的 `QEvent`
3. **处理命令行参数** — 吃掉 Qt 自己的(如 `-style fusion`), 其余的留给你
4. **管理事件循环** — `a.exec()` 启动主循环, 分发事件给窗口/控件

**Q: QApplication 是头文件内部部署的一个类是吗?**

是 C++ 类, 声明在 `<QApplication>` 头文件里. 这个头文件是 Qt 官方预先写好的, 安装在 `C:\Qt\6.10.1\mingw_64\include\QtWidgets\QApplication`. 你 `#include` 进来, 链接时去 `Qt6Widgets.dll` 里找实现.

**Q: 主循环到底在哪? `w.show()` 里有循环吗?**

`w.show()` **没有循环**, 它只把窗口标记为"可见"然后立刻返回. 真正的循环在 `a.exec()`:

```
a.exec() 内部:
   while (窗口还开着) {
       从操作系统拿一个事件
       ↓
       是鼠标点击? → 发给对应按钮
       是键盘按下? → 发给当前焦点控件
       是定时器到点? → 调用你注册的回调
       是需要重绘? → 调用 paintEvent()
       是关闭窗口? → 退出循环
   }
```

**Q: 游戏那种帧循环(如贪吃蛇每秒 20 帧)怎么实现?**

用 `QTimer`, 不能用 `while(true)`. Qt 是事件驱动框架, 你不拥有主循环, 你往循环里挂回调:

```cpp
// 构造函数里
timer = new QTimer(this);
connect(timer, &QTimer::timeout, this, &SnakeWindow::tick);
timer->start(50);       // 每 50ms 调一次 tick(), 即 20fps

// tick() 里
void tick() {
    snake.move();       // 蛇走一步
    update();           // 触发重绘 → Qt 调 paintEvent()
}
```

**Q: 程序的完整执行流是怎样的?**

```
main() 开始
  ├─ QApplication a(argc, argv)       ← 启动 Qt 引擎
  ├─ MainWindow w                    ← 创建主窗口
  ├─ w.show()                         ← 窗口显示
  └─ a.exec()                         ← 进入事件循环, 阻塞等待
       │
       └─ (用户关闭窗口) → a.exec() 返回 0 → 程序结束
```

---

## 6. QWidget / QMainWindow

**Q: QWidget 和 QMainWindow 是什么关系?**

```
QWidget                          ← 所有 UI 控件的祖宗
  ├── QFrame                     ← 带边框的控件
  ├── QAbstractButton            ← 所有按钮的基类
  ├── QMainWindow                ← 带菜单栏/状态栏/工具栏的主窗口
  └── QDialog                    ← 对话框
```

| 基类 | 是什么 |
|------|--------|
| `QWidget` | 最基础的 UI 元素. 能显示、能响应鼠标键盘. 所有控件(按钮/标签/窗口)都继承自它 |
| `QMainWindow` | 有格局的窗口. 继承 QWidget, 额外自带菜单栏/工具栏/状态栏 |
| `QDialog` | 弹窗, 用于"确认/取消" |

**Q: `show()` 是谁写的? 我需要自己写吗?**

不需要. `show()` 定义在 `QWidget` 里, 你的 `MainWindow` 通过继承链自动获得:

```
QWidget         ← show() 定义在此
  └── QMainWindow
        └── MainWindow    ← 自动获得 show()
```

**Q: MainWindow 我应该写什么?**

别人给你的: 窗口壳子 + `show()` 方法 + `.ui` 控件安装. 你要写的: 窗口里发生的所有具体行为(按钮点了干什么、数据怎么处理、键盘快捷键、拖放处理等).

---

## 7. 前向声明与 namespace Ui

**Q: `namespace Ui { class MainWindow; }` 是啥? 为什么有两个 MainWindow?**

这是**前向声明**. 项目里确实有**两个** MainWindow, 靠命名空间区分:

```
Ui::MainWindow            MainWindow
(自动生成, 界面)          (你写的, 逻辑)
       ↕ 通过指针 ui 连接
```

`Ui::MainWindow` 只负责管控件(菜单栏、状态栏位置、窗口大小). `MainWindow`(你写的)负责逻辑(点什么按钮干什么). **它们不是一个类**, 通过 `ui` 指针连在一起.

**Q: 为什么头文件里用前向声明而不是直接 include?**

```cpp
// mainwindow.h 里:
class MainWindow {
    Ui::MainWindow *ui;   // 只是指针, 编译器只需知道名字, 不需知道内容
};

// mainwindow.cpp 里:
#include "./ui_mainwindow.h"   // 这里才 include 完整定义(因为要调 setupUi)
```

好处: 改了 `.ui` 文件 → 只有 `mainwindow.cpp` 需要重编, 其他 include `mainwindow.h` 的文件不受影响. 这叫"依赖隔离".

**Q: `ui_mainwindow.h` 要自己手写吗?**

不用. `ui_mainwindow.h` 是 uic 工具从 `mainwindow.ui` **自动生成**的, 放在 build 目录里. 编译时 AUTOUIC 检测到 `.ui` 改了, 自动调 uic 重新生成.

**Q: `.ui` 文件的生命周期?**

```
写 mainwindow.ui (设计阶段)
       │
       ▼
cmake --build (构建阶段)
  → uic 读取 .ui → 生成 ui_mainwindow.h
       │
       ▼
g++ 编译 mainwindow.cpp + ui_mainwindow.h → test-1.exe
       │
       ▼
运行 test-1.exe
  → 构造函数执行 ui->setupUi(this)
  → 菜单栏、状态栏、窗口大小全部创建
```

**Q: `ui->setupUi(this)` 在干什么?**

把 Qt Designer 里拖好的菜单栏、状态栏、控件一股脑全部创建出来, 安装到 `this`(当前这个窗口)上. 内部大致等价于:

```cpp
void setupUi(QMainWindow *MainWindow) {
    MainWindow->setWindowTitle("MainWindow");
    MainWindow->resize(400, 300);
    menubar = new QMenuBar(MainWindow);
    statusbar = new QStatusBar(MainWindow);
    centralwidget = new QWidget(MainWindow);
    MainWindow->setCentralWidget(centralwidget);
}
```

没这行, 窗口就是白板.

---

## 8. Q_OBJECT 宏

**Q: Q_OBJECT 是什么宏?**

**Qt 信号槽机制的开关.** 这个宏展开后约 30 行代码, 声明了几个函数:

```cpp
// Q_OBJECT 大致等价于:
static const QMetaObject staticMetaObject;       // 类的元信息表
virtual const QMetaObject *metaObject() const;   // 运行时类型查询
virtual void *qt_metacast(const char *);         // 动态类型转换
virtual int qt_metacall(...);                    // 信号槽的调用路由
```

**有它和没它的区别:**

```cpp
class MainWindow : public QMainWindow {
    Q_OBJECT          // ← 有这行, 可以写:
    // signals:       //   声明信号 ✓
    // public slots:  //   声明槽函数 ✓
};

class PlainClass {    // ← 没 Q_OBJECT:
    // signals:  ❌   //   编译报错
};
```

**moc 在干什么?** `Q_OBJECT` 不是标准 C++(编译器不认识 `signals:`). Qt 用 **moc**(Meta-Object Compiler)预处理器扫描带有 `Q_OBJECT` 的头文件, 生成 `moc_*.cpp`(实现信号→槽的调度逻辑). CMake 的 `CMAKE_AUTOMOC ON` 就是自动触发这个步骤.

---

## 9. QT_BEGIN_NAMESPACE / QT_END_NAMESPACE

**Q: 这两个宏是干啥的?**

**默认等于什么都没写.** 展开规则:

```cpp
// 默认(99.9% 的情况):
QT_BEGIN_NAMESPACE  →  (空白)
QT_END_NAMESPACE    →  (空白)

// 所以代码实际上就是:
namespace Ui { class MainWindow; }
```

**为什么存在?** Qt 允许把整个 Qt 库塞进一个自定义命名空间(如 `namespace Qt6`), 避免和第三方库名字冲突. 如果你编译 Qt 源码时传了 `-qtnamespace Qt6`, 这两个宏就会展开:

```cpp
QT_BEGIN_NAMESPACE  →  namespace Qt6 {
QT_END_NAMESPACE    →  }
```

**宏从哪来?** 宏的内容不是你 `#define` 的, 也不在你的 CMake 里控制. 它是 **Qt 编译时**写死在 Qt 自己的头文件(`qglobal.h`)里的:

```cpp
// Qt 头文件中写死的逻辑:
#ifdef QT_NAMESPACE
#  define QT_BEGIN_NAMESPACE namespace QT_NAMESPACE {
#  define QT_END_NAMESPACE }
#else
#  define QT_BEGIN_NAMESPACE   /* 空 */
#  define QT_END_NAMESPACE     /* 空 */
#endif
```

你安装的默认 Qt 没定义 `QT_NAMESPACE`, 所以宏为空.

---

## 10. 指针与析构函数

**Q: 为什么 `Ui::MainWindow *ui` 是指针, 不是变量?**

```cpp
// mainwindow.h 里只有前向声明:
namespace Ui { class MainWindow; }   // 编译器只知道名字, 不知道大小

Ui::MainWindow *ui;   // ✅ 指针固定 8 字节(64 位), 编译器不关心指向的东西多大
Ui::MainWindow ui;    // ❌ 编译器需要算对象大小, 算不出 → 报错
```

**Q: 为什么需要析构函数? 算法题从不写.**

```cpp
// 构造函数里:
ui = new Ui::MainWindow;    //        —在堆上分配内存

// 析构函数里:
delete ui;                  //      ——对应 new, 手动释放
```

- **谁 new 谁 delete**, 配对原则.
- 算法题没写析构是因为: 没有 `new`(栈变量/STL 容器自己管内存), 不用的东西编译器自动回收. C++ 编译器甚至会悄悄生成一个空的默认析构函数, 只不过什么都不做.

---

*生成时间: 2026-07-11 | 基于 interactive 对话 + knowledge.md + 源代码注释*
