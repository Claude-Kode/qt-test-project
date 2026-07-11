# 声明最低的 cmake 版本
cmake_minimum_required(VERSION 3.16)

# 给醒目起咪名字 设定语言是 c++, 然后后面会初始化很变量名字
# 比如 PROJECT_NAME, PROJECT_VERSION 之类的东西

# project() 是 CMake 的一个分界线:
# - 之前只能做一些最基本的设置(C++ 标准、自动化开关等)
# - 之后才能调 find_package、add_executable 等需要知道项目信息的命令
project(test-1 VERSION 0.1 LANGUAGES CXX)

# 调用 qt 的自动化三个工具
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 设置 cpp 语言
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 寻找 qt 依赖包
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# 登记源文件列表. 把所有要编译的源文件列出来存到变量 PROJECT_SOURCES 里, 后面复用. 新增 .cpp 或 .h 文件就要往这里加.
set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    # 如果版本是 qt 6
    qt_add_executable(test-1
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET test-1 APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    # 安卓
    if(ANDROID)
        add_library(test-1 SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(test-1
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(test-1 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.test-1)
endif()
set_target_properties(test-1 PROPERTIES
    ${BUNDLE_ID_OPTION}
    # 这都是 macos 的设置
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    # 如果是 win 系统的话, 双击运行 exe 的话不会出现小黑窗
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS test-1
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(test-1)
endif()


# 编什么(5 个文件)、用什么编(C++17 + 找到的 Qt 库)、编出来是什么(test-1 这个 GUI 程序).
# 你手动设的:     CMAKE_AUTOUIC, CMAKE_AUTOMOC, CMAKE_AUTORCC,
#                 CMAKE_CXX_STANDARD, CMAKE_CXX_STANDARD_REQUIRED,
#                 PROJECT_SOURCES, BUNDLE_ID_OPTION

# project()给的:  PROJECT_VERSION, PROJECT_VERSION_MAJOR, PROJECT_VERSION_MINOR

# find_package给的: QT_VERSION_MAJOR, QT_VERSION

# include()给的:  CMAKE_INSTALL_LIBDIR, CMAKE_INSTALL_BINDIR

# CMake内置的:    CMAKE_CURRENT_SOURCE_DIR