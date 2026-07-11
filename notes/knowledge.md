cmake 负责自动化管理
文件之间的依赖, 链接, 生成静态库等等
一些底层指令, 平台之间可能会出现不兼容等等情况, 这些都由 cmake 进行统一自动管理
有了 cmake 你就只需要专注于构建什么 即可


build/ 目录的三大职能
1. 保存编译产物
.cpp → .obj → .exe，以及 uic 生成的 ui_*.h、moc 生成的 moc_*.cpp，所有中间产物和最终产出都在这。
2. 缓存配置信息
编译器在哪、Qt 在哪、编译选项是什么——cmake 阶段探测的结果全写入 CMakeCache.txt，下次不用重新探测。
3. 存放构建指令
build.ninja 是最终的编译规则文件，记录了每个文件怎么编译、按什么顺序、链接哪些库。ninja 读取它干活。

文件	职能
main.cpp	程序入口，只负责启动 Qt 引擎和主窗口
mainwindow.h	主窗口类的声明，描述有哪些接口
mainwindow.cpp	主窗口类的实现，描述具体行为
mainwindow.ui	界面布局的 XML（Qt Designer 画出来），描述窗口长什么样


IDE 层面(no): 
Qt Creator 不会直接读 PROJECT_SOURCES 来拼项目树. 
它读的是 build.ninja 或 compile_commands.json(CMake 生成后), 
反向推出"这个项目有哪些文件", 然后在左侧文件树显示给你看.

能不能说说  cmake 是如何工作的
就是你说 cmake 负责编译, 他什么时候被调用呢
假如说我所有的项目都写完了, 一个 .exe 文件都没有
这个时候我编译一个 main.exe 的时候就会调用 cmake 是吗
还有如果我的代码都下载给别人了
别人运行的实惠会调用 cmake 吗
一句话说: 讲讲 cmake 等 build 文件夹被调用的时机和目的
cmake 只在项目初始化时跑一次, 生成构建指令; 之后每次编译是 Make/MSBuild 在干活, 没 cmake 的事了。

配置阶段 vs 构建阶段: 不是一个动作, 是两个动作.
你用 Qt Creator 点"运行"时, 它背后做了两件事:
1. 配置阶段: cmake -B build —— CMake 扫描你的 CMakeLists.txt, 探测你电脑上的 Qt 装在哪、编译器是谁(MSVC/GCC), 然后生成一份"施工图纸"(叫 build.ninja 或 Makefile), 放在 build/ 文件夹里. 这一步不产生 .exe.
2. 构建阶段: cmake --build build —— 拿着上一步生成的"施工图纸", 调用真正的编译器(MSVC/GCC)把 .cpp 编译成 .obj, 再链接成 test-1.exe.
配置只跑一次(除非你改了 CMakeLists.txt), 之后每次改代码点运行, Qt Creator 只会走构建阶段(直接编译), 不会再配置.
把应用发给别人: 你说得对, 跟 cmake 完全没关系了.
你发给别人的是编译好的 test-1.exe 加上必要的 .dll(Qt 的运行库), 人家双击就能跑. cmake 只有开发阶段用, 用户不需要它.

第 1 次点"运行":
08:00:01  Qt Creator 发现 build/ 是空的
08:00:02  自动执行 cmake -B build     ← 这就是"配置阶段"
               ↓ cmake 干的事:
               · 找到你电脑上 Qt6 装在 C:\Qt\6.x.x
               · 找到你电脑上编译器 MSVC 2022
               · 翻译 CMakeLists.txt → 生成 build/build.ninja
08:00:05  配置结束, build/ 里多了一堆文件(build.ninja 等)
08:00:06  自动执行 cmake --build build  ← 这就是"构建阶段"
               ↓ cmake 实际调的是 ninja:
               · ninja 调 MSVC 编译 main.cpp → main.obj
               · ninja 调 MSVC 编译 mainwindow.cpp → mainwindow.obj
               · ninja 调链接器把所有 .obj + Qt .lib → test-1.exe
08:00:15  test-1.exe 生成完毕, 窗口弹出
第 2 次点"运行"(你只改了 main.cpp 里的某行代码):
08:05:00  Qt Creator 发现 build/ 已经有 build.ninja 了
08:05:00  CMakeLists.txt 也没改动
08:05:01  跳过配置阶段, 直接 cmake --build build
               ↓
               · 只重新编译 main.cpp → main.obj(其他不动)
               · 重新链接 → 新 test-1.exe
08:05:04  test-1.exe 生成完毕, 窗口弹出
第 3 次点"运行"(你往 CMakeLists.txt 里加了一个源文件):
08:10:00  Qt Creator 发现 CMakeLists.txt 变了
08:10:01  重新执行 cmake -B build     ← 又触发配置阶段
               ↓ 重新扫描, 生成新的 build.ninja(多了一个 .cpp 的编译规则)
08:10:04  然后 cmake --build build    ← 构建阶段
               ↓ 编译新增的 .cpp + 重新链接
08:10:10  新的 test-1.exe 生成


```
- 项目开工前(跑一遍, 生成构建指令)
- 你改动了 CMakeLists.txt(图纸变了, 重新生成构建指令)
```

程序阻塞: 没有返回值就不执行下一个东西
QApplication 创建 Qt 运行时 → a.exec() 启动事件循环. MainWindow 在这两步之间创建.

QWidget                          ← 所有 UI 控件的祖宗
  └── QFrame                     ← 带边框的控件
  └── QAbstractButton            ← 所有按钮的基类
  └── QMainWindow                ← 带菜单栏/状态栏/工具栏的主窗口 ★ 你用的
  └── QDialog                    ← 对话框

QWidget	
最基础的 UI 元素. 一个能显示出来的矩形方块, 能响应鼠标键盘. 所有控件(按钮、标签、文本框、窗口)都继承自它.
QMainWindow	
有格局的窗口. 继承 QWidget, 额外自带菜单栏、工具栏、状态栏、停靠窗口. 正经桌面应用的主窗口就用它.
QDialog	
弹窗. 也是 QWidget 的子类, 用于"确认/取消"这种临时对话框.

Qapplication 主要负责 

OK了, 再来说说那个 mainwindow 吧
我看到了那个 mainwindow 是一个窗口类
应该是负责管理窗口里面的一些东西
那么 mainwindow 是负责写 mainwindow里面的一些逻辑了
并且要自己写一个 show 方法吧应该?
哦不对 mainwindow 这个类是不是已经在 hpp 里面写好了? 
那么我应该开发写什么呢

mainwindow.ui 这个是用来进行 ui 设计的, 可以用 qt widget ui designer 来打开进行 ui 的设计
他其实是一个 xml 文件, 后面会被编译成 cpp 文件
这一步是 CMake 的 AUTOUIC 自动触发

运行时是 
```cpp  
运行时: setupUi() 创建控件
// mainwindow.cpp
MainWindow::MainWindow(QWidget *parent)
    : ui(new Ui::MainWindow)     // 创建 Ui::MainWindow 对象(空的)
{
    ui->setupUi(this);           // ★ 这里才真正创建菜单栏、状态栏,
                                 //   设置窗口大小, 全部安装到 this 上
}
```

写 mainwindow.ui (设计阶段)
       │
       ▼
cmake --build (构建阶段)
       │
  uic 读取 .ui → 生成 ui_mainwindow.h
       │
       ▼
g++ 编译 mainwindow.cpp + ui_mainwindow.h → test-1.exe
       │
       ▼
运行 test-1.exe
       │
  走到构造函数, 执行 ui->setupUi(this)
       │
       ▼
  窗口显示出来 (菜单栏、状态栏、400x300 都在此时创建)
-

前向声明的唯一作用
// mainwindow.h 里
namespace Ui { class MainWindow; }    ← 告诉编译器: 这个名字存在
Ui::MainWindow *ui;                   ← 编译器知道我在说谁, 不报错
如果不写这行, 编译器看到 Ui::MainWindow *ui 会说: "Ui::MainWindow? 我不认识."
前向声明 = 先报个户口, 别的东西后面再说. 真正的户口本(.ui 生成的内容) 在 .cpp 里通过 #include "./ui_mainwindow.h" 才拿来用.

- Ui::MainWindow = 界面(只负责管控件, 菜单栏/状态栏在哪、窗口多大)
- MainWindow = 你的窗口(负责逻辑, 点了按钮干什么)
它们不是一个类, 它们是通过指针 ui 连在一起的.

为什么 private 声明的是一个指针 而不是直接定义一个变量 还是这个就是一个类型的别名 ? 
对了 为什么还需要析构函数, 我写算法题的时候, 类就从来没写过析构函数 为什么 ?

// 如果这样写:
Ui::MainWindow ui;    // ❌ 编译失败

// 只能这样写:
Ui::MainWindow *ui;   // ✅ 正确
原因: 头文件里编译器不知道 Ui::MainWindow 有多大.
编译器看到 Ui::MainWindow ui 时, 需要知道这个对象占多少字节, 才能给 MainWindow 分配内存.
但 mainwindow.h 里只有前向声明:
namespace Ui { class MainWindow; }   // 只告诉名字, 没说内容
编译器不知道里面有什么成员, 算不出大小 → 报错.
指针不一样: 指针永远固定 8 字节(64 位系统), 不管它指向的东西多大. 所以只前向声明就够了.
Ui::MainWindow ui;      → 编译器: "这东西多大? 不知道, 报错!"
Ui::MainWindow *ui;     → 编译器: "指针, 8 字节, 没问题."

2. QT_BEGIN_NAMESPACE / QT_END_NAMESPACE
就是两个宏, 默认情况下什么都不做.
// 默认展开(99.9% 的情况):
QT_BEGIN_NAMESPACE  →  (空白)
QT_END_NAMESPACE    →  (空白)

// 所以你的代码实际上就是:
namespace Ui {
  class MainWindow;
}
它是干嘛的? Qt 允许你把整个 Qt 库塞进一个自定义命名空间, 避免名字冲突. 比如编译 Qt 时配置了 -qtnamespace MyQt, 这两个宏就会展开:
QT_BEGIN_NAMESPACE  →  namespace MyQt {
QT_END_NAMESPACE    →  
}

```
阶段 1: Qt 官方编译 Qt 库时
────────────────────────────
Qt 的 CMakeLists.txt 里有个选项 QT_NAMESPACE
  │
  │ 如果设了 -DQT_NAMESPACE=Qt6
  ▼
生成 qtcore-config.h, 里面写:
  #define QT_NAMESPACE Qt6
  │
  │ 然后这个文件被打包进 Qt 安装包
  ▼
C:\Qt\6.10.1\mingw_64\include\QtCore\qtcore-config.h


阶段 2: Qt 的头文件里(早就写好的)
────────────────────────────
qglobal.h 或类似头文件里:

  #ifdef QT_NAMESPACE                          ← 检查上面那个宏
  #  define QT_BEGIN_NAMESPACE namespace QT_NAMESPACE {
  #  define QT_END_NAMESPACE }
  #else
  #  define QT_BEGIN_NAMESPACE   /* 空 */
  #  define QT_END_NAMESPACE     /* 空 */
  #endif


阶段 3: 你编译项目时
────────────────────────────
#include <QApplication>
  → 连带 include 了 qglobal.h
  → qglobal.h 里检查 QT_NAMESPACE 有没有定义
  → 你装的 Qt 默认没定义 → 宏展开为空


创建了 `.vscode/c_cpp_properties.json`, 指向 `build/compile_commands.json` 解决头文件报错.
```

[【图解】Qt信号和槽机制 （Qt开发的核心、面试必问）](https://www.bilibili.com/video/BV1HWVm6uEcW/)

声明不写函数体