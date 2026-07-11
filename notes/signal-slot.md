# 信号与槽 — 精简参考

Qt 的对象间通信机制. 设计理念: 发送者和接收者完全解耦.

---

## 三个角色

```
┌──────────┐     signal      ┌────────────────────────────────┐
│  发送者   │ ──────────────→ │  接收者 (你的 MainWindow)      │
│  按钮    │                 │                                │
│  定时器   │   connect()     │  slots:                        │
│  文本框   │ ← ─ ─ ─ ─ ─ ─ │   onBtnClick()  ← 接信号的函数  │
│          │  这条线叫 connect │   onTextChanged()              │
└──────────┘                 └────────────────────────────────┘
```

| 角色 | 是什么 | 谁写 |
|------|--------|------|
| 信号 (signal) | 只声明不实现, moc 补充函数体. 发射时遍历连接表调槽 | Qt 预置(如 `clicked`) 或你声明 |
| connect | 在接收者的构造函数里调一次, 往元对象表里插一条"信号→槽"映射 | **你** |
| 槽 (slot) | 普通 C++ 函数, 多一个"可被信号调用"的注册标记 | **你** |

---

## 代码精确位置

```
mainwindow.ui                  ← 按钮在这里拖的, objectName = "myButton"
  │
  │ uic 自动生成
  ▼
ui_mainwindow.h                ← QPushButton *myButton; (自动, 不用看)
  │
  │ setupUi(this) 自动 new 按钮
  ▼
mainwindow.h                   ← 槽声明
  ┌─────────────────────────────┐
  │ class MainWindow {          │
  │     Q_OBJECT                │
  │ private slots:              │  ← ★ 槽声明区域
  │     void onBtnClick();      │  ← ★ 槽函数声明
  │ };                          │
  └─────────────────────────────┘

mainwindow.cpp                  ← connect + 槽实现
  ┌─────────────────────────────────────────────────┐
  │ MainWindow::MainWindow(QWidget *parent) {       │  ← ★ 你自己的构造函数
  │     ui->setupUi(this);                          │
  │                                                 │
  │     connect(ui->myButton, &QPushButton::clicked,│  ← ★ connect 写在这里
  │             this, &MainWindow::onBtnClick);      │
  │ }                                               │
  │                                                 │
  │ void MainWindow::onBtnClick() {                 │  ← ★ 槽实现
  │     ui->label->setText("Hello");                │
  │ }                                               │
  └─────────────────────────────────────────────────┘
```

**关键纠正:** connect 写在 **MainWindow(接收者)** 的构造函数里, 不是按钮的构造函数. 只有 MainWindow 同时认识按钮(`ui->myButton`)和自己(`this`).

---

## 完整执行链

```
鼠标松开
  │
  │ Windows WM_LBUTTONUP → a.exec() 取出 → 翻译成 QMouseEvent
  ▼
QAbstractButton::mouseReleaseEvent(event)         ← Qt 源码
  │
  │ 判断: 松手时鼠标在按钮区域内 + pressed 状态为 true
  ▼
emit clicked();                                    ← Qt 内部发射信号
  │
  │ QMetaObject::activate(按钮, 信号索引_clicked)
  │
  │ Qt 查元对象连接表 → 找到 MainWindow::onBtnClick
  ▼
MainWindow::onBtnClick() {                         ← 你的槽函数执行
    ui->label->setText("Hello");
}
```

**你写:** connect() + 槽函数. **Qt 做:** 鼠标检测 → 判断点击 → 发射信号 → 查表 → 调槽.

---

## connect 五种写法

### 1. 新式函数指针(推荐)

```cpp
connect(btn, &QPushButton::clicked,
        this, &MainWindow::onClicked);
```

编译期类型检查, 写错直接报错.

### 2. Lambda(就地写逻辑)

```cpp
connect(btn, &QPushButton::clicked,
        this, [this]() {
            ui->label->setText("Hello");
        });
```

槽函数只有一两行时用, 省一个声明.

### 3. 旧式字符串宏(不推荐)

```cpp
connect(btn, SIGNAL(clicked()),
        this, SLOT(onClicked()));
```

运行时才检查, 写错不会报错, 调试困难.

### 4. 信号连信号

```cpp
connect(a, &A::sig1, b, &B::sig2);
```

转发信号.

### 5. 带重载的信号

```cpp
connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &MainWindow::onIndexChanged);
```

信号有多个同名重载时指定具体哪一个.

---

## public slots: 的含义

```cpp
// 访问权限一样, 只是多了 "注册为槽" 的标记:
public slots:    void funcA();   // 公开 + 可接信号
protected slots: void funcB();   // 保护 + 可接信号
private slots:   void funcC();   // 私有 + 可接信号

// connect 可以连任意访问级别的槽, private slots 也能接(因为 Qt 用 moc 生成的代码间接调用)
```

`slots` 关键字编译后展开为空, 最终就是普通函数. moc 为它多生成了一份注册元数据.

---

## 信号 vs 槽 vs 普通函数

| | 信号 | 槽 | 普通函数 |
|--|------|----|---------|
| 声明区域 | `signals:` | `public/protected/private slots:` | `public/private:` |
| 有函数体吗 | 没有(你写), moc 生成 | 有(你写) | 有(你写) |
| 能直接调用吗 | 可以, 等同于 emit | 可以 | 可以 |
| 能被 connect 吗 | 只有信号做发送者 | 可以做接收者 | 不可以 |
| 返回类型 | 必须是 void | 任意 | 任意 |

---

## 常见应用场景

| 场景 | 代码 |
|------|------|
| 按钮点击 | `connect(btn, &QPushButton::clicked, this, &MyClass::onClick);` |
| 文本框内容变化 | `connect(edit, &QLineEdit::textChanged, this, &MyClass::onTextChanged);` |
| 滑块值变化 | `connect(slider, &QSlider::valueChanged, this, &MyClass::onValueChanged);` |
| 定时器 | `connect(timer, &QTimer::timeout, this, &MyClass::tick);` |
| 跨线程 | `connect(worker, &Worker::done, this, &MainWindow::onDone);` |


## Q_OBJECT 的作用

有了它才能写 `signals:` / `slots:` / `connect()`. moc 扫描带 `Q_OBJECT` 的头文件, 生成 `moc_*.cpp`(实现信号→槽的调度路由 + 元信息表).
