// GUI 应用管理器, 里面只有一个类就是 qapplication
#include <QApplication>

#include "mainwindow.h"

int main(int argc, char* argv[]) {
  // 创建对象的时候 相当于准备各种事件循环了
  QApplication a(argc, argv);
  // 这个就是那个背景板住窗户口
  MainWindow w;
  // 展示主窗口
  w.show();
  // 这个是真正的循环
  return a.exec();
}
