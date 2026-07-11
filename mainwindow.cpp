#include "mainwindow.h"


// 不是, 完全不用手写. ui_mainwindow.h 是 uic 工具从 mainwindow.ui 自动生成的, 你碰都不用碰.
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent): 
  QMainWindow(parent), ui(new Ui::MainWindow) {

  ui -> setupUi(this);
  connect(
    ui -> myButton, 
    &QPushButton::clicked,
    this, 
    &MainWindow::onMyClicked
  );

  connect(
    ui -> numButton,
    &QPushButton::clicked,
    this, 
    [=]() {
      static int count = 0;
      count ++;
      ui -> numButton -> setText("点了我 " + QString::number(count) + " 次");
    }
  );
}

MainWindow::~MainWindow() { 
  delete ui; 
}

// 都是通过 ui 访问对象, 然后调用函数
// ui 对象里具体有什么, 取决于你在 .ui 里拖了哪些控件. 你当前的 .ui 生成了这些成员:
void MainWindow::onMyClicked() {
  ui -> myLabel -> setText("Hello");         
  ui -> myButton -> setText("已点击");        
  ui -> statusbar -> showMessage("通知");     
  this -> resize(600, 400);                 
  // QApplication::quit();    
}