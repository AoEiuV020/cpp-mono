# C++ Mono - C++ 多模块项目（静态链接 vs 动态库对比）

使用 **CMake** 管理的多模块项目，对比静态链接与动态链接的实际差异。

## 项目结构

```
cpp-mono/
├── CMakeLists.txt         # 根CMake配置
├── packages/              # 库模块
│   ├── common/           # 通用库
│   │   ├── logger.h/cpp  # 业务逻辑
│   │   ├── utils.h
│   │   └── c_api.h/cpp   # C导出层（动态库用）
│   ├── mathlib/          # 数学计算库
│   │   ├── calculator.h/cpp
│   │   └── c_api.h/cpp
│   └── stringlib/        # 字符串处理库
│       ├── processor.h/cpp
│       └── c_api.h/cpp
├── apps/
│   ├── static-app/       # 静态链接版本（直接调用C++类）
│   └── dynamic-app/      # 动态链接版本（通过C API调用.dylib）
├── scripts/
│   └── build.sh          # 构建脚本
└── build/                # 构建输出
    ├── static/
    │   └── bin/static-app
    └── dynamic/
        ├── bin/dynamic-app
        └── lib/
            ├── libcommon.dylib
            ├── libmathlib.dylib
            └── libstringlib.dylib
```

## 快速开始

### 构建

```bash
./scripts/build.sh
```

### 运行

```bash
# 静态链接版本
./build/static/run.sh

# 动态链接版本
./build/dynamic/run.sh
```

两个版本功能完全相同，输出结果一致。

## 构建产物对比

详见 [md/构建测试总结.md](md/构建测试总结.md)

### 静态链接
- **static-app**: 60K
- **总计**: 60K

### 动态链接
- **dynamic-app**: 37K
- **libcommon.dylib**: 40K
- **libmathlib.dylib**: 39K
- **libstringlib.dylib**: 42K
- **总计**: 156.8KB

⚠️ 动态链接版本比静态链接大 **160.58%**

## 技术要点

### CMake 构建系统
- 使用模块化的 CMakeLists.txt 配置
- 通过 `BUILD_SHARED_LIBS` 选项控制编译静态库还是动态库
- 支持跨平台构建（macOS/Linux）

### 动态库生成
- 使用 `-DBUILD_SHARED_LIBS=ON` 生成 `.dylib`（macOS）或 `.so`（Linux）
- 每个库的 `c_api.cpp` 提供 C 导出层
- C 导出层只做类型转换，调用原始 C++ 代码（确保静态和动态版本逻辑一致）

### C兼容层
- `dynamic-app` 通过 C API 调用动态库
- 使用 `void*` 指针管理 C++ 对象（避免 ABI 兼容性问题）
- `rpath` 设置为相对路径（`@executable_path/lib` 或 `$ORIGIN/lib`）

## 验证动态链接

```bash
# macOS
otool -L build/dynamic/bin/dynamic-app

# Linux
ldd build/dynamic/bin/dynamic-app
```

输出应显示对三个 `.dylib` 的依赖。

## 架构设计

### 代码复用
- **业务逻辑**: 在 `packages/*/` 的 C++ 类中实现
- **静态链接**: 直接调用 C++ 类
- **动态链接**: c_api 层包装 C++ 类，通过 C API 调用

关键：两种方式执行**完全相同**的代码。

### 模块依赖
```
common (基础库)
  ↓
mathlib, stringlib (依赖 common)
  ↓
static-app (直接调用C++类)
dynamic-app (C API调用.dylib)
```

## 环境要求

- CMake 3.15+
- C++17 编译器
- macOS / Linux

## 项目特点

### 与 Go 版本的对比
本项目是 [go-mono](../go-mono) 的 C++ 实现版本，两者设计理念相同：

1. **相同的架构**: 三个库模块 + 两个应用
2. **相同的功能**: 数学运算和字符串处理
3. **相同的对比**: 静态链接 vs 动态链接
4. **不同的实现**: 
   - Go: 使用 Go Workspace + `-buildmode=c-shared`
   - C++: 使用 CMake + C++ 类 + C兼容层

### C++ 项目的特点
- **类型安全**: 使用 C++ 类封装业务逻辑
- **CMake 管理**: 现代 C++ 项目的标准构建工具
- **跨平台**: 支持 macOS、Linux 和 Windows
- **性能优异**: 编译型语言，运行时开销小
- **C兼容**: 通过 C API 实现动态库导出

## 文档

- [项目结构说明.md](md/项目结构说明.md) - 详细的模块说明和API文档
- [构建测试总结.md](md/构建测试总结.md) - 构建产物大小对比和分析

## 学习价值

本项目适合用于学习：
- C++ 多模块项目组织
- CMake 构建系统
- 静态链接 vs 动态链接
- C/C++ 混合编程
- 动态库导出和符号可见性
- 跨平台构建配置

---

**创建日期**: 2025年11月23日
