# Qt CMake 构建三步流程

> 项目根目录: `C:\Code\QT-Projects\test-1`

---

## 1. 配置 — 生成构建文件

### 命令

```powershell
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" -B build -G Ninja `
  -DCMAKE_BUILD_TYPE=Debug `
  -DCMAKE_PREFIX_PATH="C:\Qt\6.10.1\mingw_64" `
  -DCMAKE_CXX_COMPILER="C:\Qt\Tools\mingw1310_64\bin\g++.exe" `
  -DCMAKE_MAKE_PROGRAM="C:\Qt\Tools\Ninja\ninja.exe"
```

### 参数说明

| 参数 | 含义 |
|------|------|
| `-B build` | 在 `build/` 目录下生成所有构建文件 |
| `-G Ninja` | 用 Ninja 作为构建工具(比 Makefile 更快) |
| `-DCMAKE_BUILD_TYPE=Debug` | Debug 编译模式(保留调试信息, 不优化) |
| `-DCMAKE_PREFIX_PATH=...` | Qt 6.10.1 的安装路径, 让 `find_package` 能找到 Qt |
| `-DCMAKE_CXX_COMPILER=...` | 指定用 MinGW 的 g++ 编译器 |
| `-DCMAKE_MAKE_PROGRAM=...` | Ninja 工具的位置 |

### 执行时机

项目首次初始化. 之后只有改了 `CMakeLists.txt` 才需要重跑.

### 产出

`build/` 目录被创建, 内含 `build.ninja`、`CMakeCache.txt`、`compile_commands.json` 等文件.

---

## 2. 构建 — 编译 + 链接

### 命令

```powershell
& "C:\Qt\Tools\CMake_64\bin\cmake.exe" --build build
```

### 执行时机

每次改了 `.cpp` / `.h` / `.ui` 都要跑一次.

### 构建过程 (ninja 调用 g++)

1. **uic:** `mainwindow.ui` → `ui_mainwindow.h`
2. **moc:** `mainwindow.h` → `moc_mainwindow.cpp`
3. **g++ 编译** `main.cpp`、`mainwindow.cpp`、`moc_mainwindow.cpp` → `.obj`
4. **链接** 所有 `.obj` + `Qt6Widgets.dll` → `build/test-1.exe`

---

## 3. 运行

### 命令

```powershell
$env:PATH = "C:\Qt\6.10.1\mingw_64\bin;" + $env:PATH
.\build\test-1.exe
```

### 命令说明

| 命令 | 含义 |
|------|------|
| `$env:PATH = ...` | 把 Qt 的 DLL 目录加到 PATH 最前面, 让系统能找到 `Qt6Widgets.dll` 等 |
| `.\build\test-1.exe` | 运行程序 |

### 执行时机

构建成功后.

### 为什么必须设 PATH

`test-1.exe` 依赖 `Qt6Widgets.dll` 等 DLL, 它们位于 `C:\Qt\6.10.1\mingw_64\bin\`.

Windows 找 DLL 只检查两个位置: exe 所在目录 + PATH. DLL 和 exe 不在一起, 所以必须把 DLL 目录加到 PATH.

> **注意:** 每次新开终端窗口 PATH 都会重置, 所以这两行每次都要跑.

---

## 4. 日常循环

```
改代码 → 构建(第 2 步) → 运行(第 3 步)
   ↑                            ↓
   └──────── 继续改 ────────────┘
```

> **提示:** 第 1 步 (配置) 只在首次初始化或改了 `CMakeLists.txt` 时才需要.
