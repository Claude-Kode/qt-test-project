# Qt6 Widgets 分阶段学习计划

## 第一阶段：Hello Qt — 认识项目骨架（1-2天）

**目标：** 能自己建一个 CMake Qt6 项目并跑出窗口。

- `CMakeLists.txt` 每行是什么意思（`find_package`、`qt_add_executable`、`target_link_libraries`）
- `QApplication` 是干什么的
- `QWidget` — 窗口的最基类
- 编译、运行一条龙

**产出：** 弹一个 400x300 的空白窗口。

---

## 第二阶段：信号与槽（2-3天）

**目标：** 理解 Qt 最核心的通信机制。

- `QPushButton` + `clicked` 信号
- 信号与槽的手写连接（`connect` 的五种写法，重点教新式函数指针写法）
- `QLabel` 显示/修改文字
- 槽函数是什么、怎么声明
- lambda 当槽用

**产出：** 点按钮，标签上的数字 +1（一个计数器）。

---

## 第三阶段：布局管理（2-3天）

**目标：** 控件不再靠绝对坐标硬摆。

- `QVBoxLayout` / `QHBoxLayout` / `QGridLayout`
- `QLineEdit`（文本框）、`QTextEdit`（多行）
- `QCheckBox`、`QRadioButton`
- `setSizePolicy` 和弹簧（`addStretch`）

**产出：** 一个简易登录表单（用户名 + 密码 + 登录按钮，居中排列）。

---

## 第四阶段：事件 & 绘图（2-3天）

**目标：** 理解 Qt 事件循环，能自定义绘制。

- `QEvent` 和事件循环简介
- 重写 `paintEvent` — `QPainter` 画线、矩形、文字
- 鼠标事件：`mousePressEvent`、`mouseMoveEvent`
- `QTimer`：定时器触发刷新

**产出：** 一个可鼠标拖拽画方块的小画板，或一个简易时钟。

---

## 第五阶段：对话框 & 多窗口（1-2天）

**目标：** 学会多窗口交互。

- `QDialog`：模态/非模态
- `QMessageBox`、`QFileDialog`、`QInputDialog`
- 主窗口传数据给子窗口，子窗口返回数据

**产出：** 一个记事本雏形（菜单栏 + 打开文件 + 保存文件 + 关于对话框）。接触 `QMainWindow`。

---

## 第六阶段：模型/视图（2-3天）

**目标：** 学会列表、表格、树。

- `QListWidget` / `QTableWidget`（简单入门）
- 进阶：`QListView` + `QStringListModel`（理解分离架构）
- `QStandardItemModel` + `QTreeView`

**产出：** 一个简易 Todo 列表（增删改 + 复选框勾选完成）。

---

## 第七阶段：综合项目（3-5天）

把前六个阶段串起来，做个像样的东西：

- **计算器**：网格布局 + 信号槽 + 表达式解析
- **俄罗斯方块 / 贪吃蛇**：`QPainter` 绘制 + `QTimer` 驱动 + 键盘事件

---

## 关于 QML / Qt Quick

Widgets 是传统 C++ 桌面 UI，QML 是声明式语言写界面（像 CSS + JSON），主要给移动端和炫酷 UI 用。先吃透 Widgets，等第七阶段做完再了解——那时已有 C++ 工程底子，上手 QML 就是多学一门 DSL 的事。
