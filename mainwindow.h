#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>

// 2QT_BEGIN_NAMESPACE / QT_END_NAMESPACE
// 就是两个宏, 默认情况下什么都不做.
// // 默认展开(99.9% 的情况):
// QT_BEGIN_NAMESPACE  →  (空白)
// QT_END_NAMESPACE    →  (空白)

// // 所以你的代码实际上就是:
// namespace Ui {
//   class MainWindow;
// }
// 它是干嘛的? Qt 允许你把整个 Qt 库塞进一个自定义命名空间, 避免名字冲突. 比如编译 Qt 时配置了 -qtnamespace MyQt, 这两个宏就会展开:
// QT_BEGIN_NAMESPACE  →  namespace MyQt {
// QT_END_NAMESPACE    →  }

QT_BEGIN_NAMESPACE
// 作用: 允许用户把整个 Qt 库塞进一个自定义命名空间, 
// 避免和第三方库的名字冲突. 你基本不会碰到需要配置的场景, 
// 知道它在默认情况下"等于啥都没写"就行了.
// 总之就是防止出现 第三方库也有 UI namespace 从而产生命名冲突对吧
// 那么要是用的话 我就在上面 写一下 #define 那个 然后 namespace 之类的是不是就行了(标准实现方式吗)
// 然后如果需要改就是在 cmake 里面加编译指令就好了
namespace Ui {
  // 这里是一个前向声明
  // 这里的 Ui::MainWindow 和 MainWindow是两个东西, 不是重写, 我是傻福
  // 这里的就跟他的名字一样, 主负责 ui 设计, 菜单按钮之类的东西喵 
  class MainWindow;
}
QT_END_NAMESPACE

// 集成自 QMainWindow
// QWidget         ← show() 定义在这里, 你继承下来了
//   └── QMainWindow
//         └── MainWindow    ← 你写的类, 自动获得 show()
class MainWindow : public QMainWindow {
  // Qt 信号槽机制的开关. 这个宏展开后约 30 行代码, 核心作用是声明几个函数:
  // Q_OBJECT 大致等价于往你的类里插入了:
  // static const QMetaObject staticMetaObject;   // 类的元信息表
  // virtual const QMetaObject *metaObject() const;  // 运行时类型查询
  // virtual void *qt_metacast(const char *);      // 动态类型转换
  // virtual int qt_metacall(...);                 // 信号槽的调用路由
  Q_OBJECT

 public:
  MainWindow(QWidget* parent = nullptr);
  ~MainWindow();

 public slots:  
  void onClicked();

 private:
  Ui::MainWindow* ui;
};
#endif  // MAINWINDOW_H
