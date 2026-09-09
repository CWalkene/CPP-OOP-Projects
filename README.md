# CPP-OOP-Projects

通过三个独立的命令行项目，练习 C++ 的类与对象、封装、函数重载、继承、多态，以及动态内存管理。

本仓库包含图书管理、物流跟踪和大学人员管理三个示例。每个项目均位于单独的 `.cpp` 文件中，拥有自己的 `main()`，可以分别编译和运行。

## 项目概览

| 项目 | 源文件 | 已实现功能 | 主要学习内容 |
| --- | --- | --- | --- |
| 图书管理系统 | `LibraryManagementSystem.cpp` | 添加图书、展示书目、按 ID 或标题查询、借书和还书 | 封装、构造函数重载、成员函数重载、`std::vector` |
| 物流跟踪系统 | `ShipmentTrackingSystem.cpp` | 添加运单、追加包裹、追加物流状态、展示记录、查询运单 | 嵌套结构体、指针、动态数组、手动内存管理 |
| 大学人员管理系统 | `UniversityManagementSystem.cpp` | 添加五类人员、统一展示人员信息 | 继承、虚继承、多重继承、运行时多态、虚析构函数 |

物流跟踪系统主要采用结构体与自由函数组织业务，可与另外两个基于类的项目对照阅读。

### 目录结构

```text
CPP-OOP-Projects/
├── LibraryManagementSystem.cpp
├── ShipmentTrackingSystem.cpp
├── UniversityManagementSystem.cpp
└── README.md
```

## 快速开始

### 环境要求

- 支持 **C++11 或更新标准**的 C++ 编译器。
- 可运行命令行程序的终端。
- Git，仅在通过克隆方式获取源码时需要。

以下示例统一使用 C++17 编译模式，不代表项目依赖 C++17 专属特性。

项目仅使用 C++ 标准库，没有额外依赖，也不需要数据库或网络服务。

### 1. 获取源码

```bash
git clone https://github.com/CWalkene/CPP-OOP-Projects.git
cd CPP-OOP-Projects
```

### 2. 分别编译

在已安装 GCC 的 Linux、macOS 或其他兼容终端中执行：

```bash
mkdir -p build

g++ -std=c++17 -Wall -Wextra -pedantic \
    LibraryManagementSystem.cpp -o build/library

g++ -std=c++17 -Wall -Wextra -pedantic \
    ShipmentTrackingSystem.cpp -o build/shipment

g++ -std=c++17 -Wall -Wextra -pedantic \
    UniversityManagementSystem.cpp -o build/university
```

使用 Clang 时，可以将 `g++` 替换为 `clang++`。

> **请勿将三个源文件链接为同一个可执行文件。**
>
> 每个文件都定义了独立的 `main()`。例如，`g++ *.cpp -o app`
> 会因重复入口定义而产生链接错误。

### 3. 运行项目

每次选择一个程序运行：

```bash
./build/library
```

```bash
./build/shipment
```

```bash
./build/university
```

### Windows：PowerShell + MinGW-w64

以下命令要求 `g++` 已加入 `PATH`：

```powershell
New-Item -ItemType Directory -Force build | Out-Null

g++ -std=c++17 -Wall -Wextra -pedantic LibraryManagementSystem.cpp -o build/library.exe
g++ -std=c++17 -Wall -Wextra -pedantic ShipmentTrackingSystem.cpp -o build/shipment.exe
g++ -std=c++17 -Wall -Wextra -pedantic UniversityManagementSystem.cpp -o build/university.exe

.\build\library.exe
```

运行其他项目时，将最后一行的程序名替换为 `shipment.exe` 或 `university.exe`。

## 项目详解

### 1. 图书管理系统

使用 `Book` 表示图书，使用 `Library` 管理图书集合。

每本图书包含：

- 图书 ID
- 标题
- 作者
- 可借阅状态

#### 菜单

```text
Library Management System
1. Add Book
2. Display All Books
3. Search Book by ID
4. Search Book by Title
5. Borrow Book
6. Return Book
7. Exit
```

#### 功能说明

- **添加图书**：通过菜单添加时，检查 ID 是否重复。
- **展示书目**：显示所有图书及其借阅状态。
- **按 ID 查询**：返回匹配的图书信息。
- **按标题查询**：使用区分大小写的完整匹配，可展示多本同名图书。
- **借阅图书**：将可借阅状态切换为已借出。
- **归还图书**：将已借出状态切换为可借阅。
- **状态检查**：重复借阅或归还未借出的图书时，给出提示。

#### 操作示例

以下是根据源码整理的交互示例：

```text
Enter your choice: 1

Enter Book ID: 101
Enter Title: C++ Primer
Enter Author: Stanley B. Lippman
Book added successfully.
```

随后选择菜单 `5`，输入 `101` 借阅；再选择菜单 `3` 查询，图书状态应显示为：

```text
Status: Borrowed
```

### 2. 物流跟踪系统

使用 `Shipment` 组织运单数据，并通过动态数组保存包裹和状态更新记录。

#### 数据模型

| 结构体 | 用途 |
| --- | --- |
| `Date` | 保存日、月、年 |
| `Location` | 保存城市和国家 |
| `Package` | 保存包裹描述、重量和价值 |
| `ShipStatus` | 保存状态、更新时间和位置 |
| `Shipment` | 聚合运单 ID、包裹、起终点、状态记录和发货日期 |

#### 菜单

```text
1. Add Shipment
2. Add Package
3. Add Status Update
4. Display All Shipments
5. Search for Shipment Details
0. Exit
```

#### 功能说明

- 一次添加多条运单。
- 向已有运单追加包裹。
- 向已有运单追加物流状态。
- 展示运单、包裹明细和状态记录。
- 按运单 ID 或目的地城市查询。
- 添加运单、追加包裹及追加状态时，要求运单 ID 为四位整数。
- 校验日期范围及月份天数，包含闰年处理；年份范围为 `1900–2100`。

目的地城市查询使用区分大小写的完整匹配。


### 3. 大学人员管理系统

通过共同基类 `Person` 组织不同类型的人员，并使用 `std::vector<Person*>` 统一保存对象。

#### 支持的人员类型

| 类型 | 主要信息 |
| --- | --- |
| `Student` | 姓名、ID、邮箱、专业、GPA |
| `Professor` | 基本信息、薪资、院系、授课列表 |
| `AdministrativeStaff` | 基本信息、薪资、办公室、主管 |
| `Dean` | 教授及行政信息、预算、学术愿景 |
| `VicePresident` | 院长相关信息、负责区域 |

#### 菜单

```text
Menu Options:
1. Add Student
2. Add Professor
3. Add Administrative Staff
4. Add Dean
5. Add Vice President
6. Display All Personnel
7. Exit
```

#### 继承关系

箭头表示“基类 → 派生类”，标注 `virtual` 的边表示虚继承：

```mermaid
flowchart TD
    Person -->|virtual| Student
    Person -->|virtual| Employee
    Employee -->|virtual| Professor
    Employee -->|virtual| AdministrativeStaff
    Professor --> Dean
    AdministrativeStaff --> Dean
    Dean --> VicePresident
```

#### 设计要点

- `Person::displayInfo()` 是虚函数。
- 派生类通过 `override` 提供各自的信息展示逻辑。
- 通过 `Person*` 调用 `displayInfo()`，展示对应的实际人员类型。
- 虚继承用于共享继承路径中的基类子对象。
- `Person` 提供虚析构函数，支持通过基类指针销毁派生类对象。
- `VicePresident::displayInfo()` 使用 `final`，禁止进一步重写该方法。

当前功能集中在人员录入与展示，不包含课程选课、成绩管理或薪资结算。

## 面向对象与内存管理

| 概念 | 对应实现 |
| --- | --- |
| 封装 | `Book` 将图书数据设为私有成员，通过成员函数访问和修改 |
| 构造函数重载 | `Book` 提供不同参数形式的构造函数 |
| 成员函数重载 | `Library::addBook()`、`Library::search()` |
| 对象组合 | `Library` 使用 `std::vector<Book>` 保存图书 |
| 继承与多态 | 大学人员系统的 `Person` 类型体系 |
| 多重继承 | `Dean` 同时继承 `Professor` 和 `AdministrativeStaff` |
| 虚继承 | 人员类型体系中的共享基类 |
| 动态数组 | 运单、包裹和物流状态数组 |
| 手动资源释放 | 物流系统的 `freeMemory()` 和人员系统退出时的 `delete` |
