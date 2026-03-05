# BR2W - Buildroot 外部树管理工具

![LOGO](br2w.png)

一个模块化的 C 语言工具，用于管理 Buildroot 外部树（BR2_EXTERNAL）。**解决多版本 Buildroot 共存问题，避免切换版本时重复构建，简化日常开发流程。**

> **工具说明**：
> - `br2-bootstrap`：初始化工具（编译本项目生成，**一次性使用**）
> - `br2w`：日常开发包装脚本（由 br2-bootstrap 生成，**每天使用**）

## 为什么需要这个工具？

### 开发 Buildroot 项目时的痛点

如果你在开发嵌入式 Linux 项目，可能遇到过这些问题：

#### 传统方式的问题

```bash
# 问题 1: 切换 Buildroot 版本，之前的构建全部丢失
cd buildroot-2024.05/
make myboard_defconfig
make -j8                    # 构建 2 小时...

# 升级到新版本
cd ../buildroot-2025.02/
make myboard_defconfig      # 之前的构建全丢了！
make -j8                    # 又要重新构建 2 小时...

# 问题 2: 命令又长又繁琐
cd buildroot-2024.05/
make BR2_EXTERNAL=/long/path/to/my/external O=/another/long/path/output myboard_defconfig
make BR2_EXTERNAL=/long/path/to/my/external O=/another/long/path/output menuconfig
make BR2_EXTERNAL=/long/path/to/my/external O=/another/long/path/output -j8

# 问题 3: 配置文件到处都是，容易搞混
buildroot-2024.05/configs/myboard_defconfig    # 还是在这？
my_project/configs/myboard_defconfig           # 还是在这？
output/myboard/.config                         # 实际用的是这个
```

#### 使用 BR2W(BR2 Bootstrap) 后

```bash
# 一次性初始化
./br2-bootstrap demo myboard

# 日常开发，只需要 4 个简单命令，在项目根目录执行
./br2w init         # 加载配置
./br2w menuconfig   # 配置
./br2w save         # 保存
./br2w build        # 构建

# 切换 Buildroot 版本？没问题！
BR_VER=2025.02 ./br2-bootstrap demo myboard
./br2w build        # 继续用之前的配置，增量构建，不用重头来！
```



## 核心价值

### 1. **版本隔离 - 多版本 Buildroot 和平共处**

```
your-project/
├── buildroot-2024.05/      ← 旧版本
├── buildroot-2025.02/      ← 新版本
├── br2-external-demo/      ← 你的配置（所有版本共享）
│   └── configs/
│       └── demo_myboard_defconfig  ← 核心：统一的 defconfig
└── out/myboard/            ← 构建输出（独立于 Buildroot 版本）
```

**关键**：`defconfig` 保存在外部树中，切换 Buildroot 版本时不丢失配置！

### 2. **简化命令 - 一个脚本搞定所有操作**

不再需要记住复杂的 `make BR2_EXTERNAL=... O=... ...` 命令：

| 传统方式 | BR2 Bootstrap |
|---------|--------------|
| `cd buildroot && make BR2_EXTERNAL=../ext O=../out demo_defconfig` | `./br2w init` |
| `cd buildroot && make BR2_EXTERNAL=../ext O=../out menuconfig` | `./br2w menuconfig` |
| `cd buildroot && make BR2_EXTERNAL=../ext O=../out savedefconfig BR2_DEFCONFIG=../ext/configs/demo_defconfig` | `./br2w save` |
| `cd buildroot && make BR2_EXTERNAL=../ext O=../out -j$(nproc)` | `./br2w build` |

### 3. **统一目录 - 不用来回切换目录**

传统方式需要频繁 `cd`：
```bash
cd buildroot/            # 执行 make
cd ../my_external/       # 修改配置
cd ../output/            # 查看产物
cd ../buildroot/         # 再次执行 make
```

使用 BR2 Bootstrap，**一直待在项目根目录**：
```bash
# 所有操作都在项目根目录执行
./br2w menuconfig       # 配置
vim br2-external-demo/configs/demo_myboard_defconfig  # 修改 defconfig
./br2w build           # 构建
ls out/myboard/images/ # 查看产物
```

## 快速开始

### 第一步：编译 br2-bootstrap 工具

```bash
# 克隆本项目（br2w）
git clone https://github.com/hankerpotato/br2w.git
cd br2w

# 编译生成 br2-bootstrap 工具
make

# 可选：安装到系统（这样任何地方都能用）
sudo make install
```

### 第二步：使用 br2-bootstrap 初始化你的项目

```bash
# 进入你的工作目录
cd /path/to/your/project

# 使用 br2-bootstrap 初始化（自动创建 br2w 脚本）
# 这一步会创建：
#   - br2-external-<name>/ 外部树
#   - br2w 包装脚本（核心工具！）
#   - out/<board>/ 构建输出目录
/path/to/br2w/br2-bootstrap demo myboard

# 或者如果安装到了系统：
br2-bootstrap demo myboard
```

### 第三步：使用 br2w 进行日常开发

```bash
# 之后所有操作都用 br2w（在项目根目录执行）
./br2w init         # 加载 defconfig
./br2w menuconfig   # 打开配置界面
./br2w save         # 保存配置到 br2-external-demo/configs/
./br2w build -j8    # 编译构建

# 生成的文件在：
ls out/myboard/images/  # 最终镜像文件
```

**重点**：
- `br2-bootstrap`：**只用一次**，用来初始化项目结构
- `br2w`：**每天使用**，所有日常开发命令都通过它

### 使用特定 Buildroot 版本

```bash
# 方式 1: 使用已有的 Buildroot
BR_DIR=/path/to/buildroot ./br2-bootstrap demo myboard

# 方式 2: 指定版本（会自动查找 buildroot-2024.05/）
BR_VER=2024.05 ./br2-bootstrap demo myboard

# 方式 3: 指定版本并自动下载
BR_VER=2024.05 ./br2-bootstrap demo myboard --fetch
```

### 多板子配置

```bash
# 为同一个项目创建多个板子配置
./br2-bootstrap myproject board1
./br2-bootstrap myproject board2

# 每个板子独立管理：
# br2-external-myproject/configs/myproject_board1_defconfig
# br2-external-myproject/configs/myproject_board2_defconfig
# out/board1/
# out/board2/
```

## 📦 使用 br2-bootstrap 后生成的项目结构

```
your-project/
├── br2w                       # 日常使用的包装脚本（核心！）
├── buildroot-2024.05/         # Buildroot 源码
├── br2-external-demo/         # 外部树（你的配置）
│   ├── external.desc          # BR2_EXTERNAL 描述文件
│   ├── external.mk            # 构建系统集成
│   ├── Config.in              # Kconfig 入口
│   ├── README.md              # 说明文档
│   ├── configs/               # 核心：defconfig 配置文件
│   │   └── demo_myboard_defconfig  ← 你的配置保存在这里！
│   ├── board/demo/myboard/    # 板级文件（rootfs overlay, post-build 脚本等）
│   └── package/               # 自定义软件包
└── out/myboard/               # 构建输出（不要提交到 git）
    ├── build/                 # 各软件包的编译目录
    ├── host/                  # 主机工具
    ├── images/                # 最终镜像（内核、rootfs 等）
    │   ├── Image
    │   ├── rootfs.ext4
    │   └── ...
    ├── staging/               # 目标文件系统的开发版本
    └── target/                # 目标根文件系统
```

### 核心：defconfig 的作用

**defconfig 是整个配置的核心**，保存了：
- 目标架构（ARM、x86、RISC-V 等）
- 工具链配置
- 内核版本和配置
- 根文件系统类型
- 所有选中的软件包
- 系统配置（主机名、密码等）

保存在 `br2-external-demo/configs/` 中，**与 Buildroot 版本无关**，可以在不同版本间复用！

## 🔧 br2w 命令详解

`br2w` 是生成的包装脚本，封装了所有常用操作：

```bash
./br2w init          # 从 defconfig 初始化 .config
./br2w menuconfig    # 文本界面配置（推荐）
./br2w nconfig       # 另一种文本界面
./br2w xconfig       # Qt 图形界面（需要安装 Qt）
./br2w gconfig       # GTK 图形界面（需要安装 GTK）
./br2w save          # 保存当前配置到 defconfig
./br2w build         # 全量构建
./br2w build -j8     # 并行构建（8 线程）
./br2w clean         # 清理构建输出
./br2w show          # 显示当前配置路径
```

### 高级用法

```bash
# 只编译某个包
./br2w build busybox-rebuild

# 只编译内核
./br2w build linux-rebuild

# 清理某个包后重新编译
./br2w build busybox-dirclean
./br2w build busybox

# 查看所有 make 目标
./br2w build help
```

## 技术特点
### 模块化架构

```
9 个独立模块：
├── config          - 配置管理（命令行、环境变量）
├── buildroot       - Buildroot 管理（自动检测、下载）
│   ├── resolver    - 目录解析（3 级优先级）
│   └── fetcher     - 自动下载和解压
├── external        - 外部树结构管理
├── generator       - 文件生成器
│   ├── file_gen    - 配置文件生成
│   └── wrapper_gen - br2w 脚本生成
└── utils           - 通用工具集
    ├── logger      - 日志系统
    ├── string      - 字符串处理
    └── path        - 路径操作
```

每个模块职责单一，**互不依赖**，方便未来扩展功能。

## 📚 开发工作流示例

### 场景 1：新项目快速启动

```bash
# 1. 下载本工具并编译
git clone https://github.com/YOUR_USERNAME/br2-bootstrap
cd br2-bootstrap
make

# 2. 创建你的项目
cd /path/to/your/project
/path/to/br2-bootstrap/br2-bootstrap myproject board1 --fetch

# 3. 配置并构建
./br2w init
./br2w menuconfig
# 选择：
#   - Target: ARM Cortex-A53
#   - Toolchain: External Linaro
#   - Kernel: Linux 6.1
#   - Packages: busybox, dropbear, etc.
./br2w save
./br2w build -j$(nproc)

# 4. 生成的镜像在：
ls out/board1/images/
```

### 场景 2：测试新版本 Buildroot

```bash
# 当前使用 2024.05
./br2w build    # 正常使用

# 想测试 2025.02 新特性
BR_VER=2025.02 ./br2-bootstrap myproject board1 --fetch
./br2w build    # 使用同样的配置，增量编译

# 如果有问题，随时切回去
BR_VER=2024.05 ./br2-bootstrap myproject board1
./br2w build
```

### 场景 3：多人协作

```bash
# 开发者 A：创建基础配置
./br2-bootstrap company product
./br2w init
./br2w menuconfig
./br2w save

# 提交到 git（只提交 defconfig）
git add br2-external-company/configs/company_product_defconfig
git commit -m "feat: Initial product configuration"
git push

# 开发者 B：拉取并使用
git pull
./br2-bootstrap company product
./br2w init     # 自动应用 A 的配置
./br2w build
```

## 🎓 最佳实践

### 推荐做法

1. **提交到 git 的内容**：
   ```bash
   git add br2-external-*/configs/  # defconfig 文件（核心）
   git add br2-external-*/board/    # 板级文件
   git add br2-external-*/package/  # 自定义包
   ```

2. **不要提交**：
   ```bash
   # 在 .gitignore 中排除
   out/              # 构建输出
   buildroot-*/      # Buildroot 源码（团队各自下载）
   br2w              # 生成的脚本
   br2-bootstrap     # 编译的二进制
   ```

3. **修改配置后记得保存**：
   ```bash
   ./br2w menuconfig
   ./br2w save       # 重要！将 .config 保存回 defconfig
   git add br2-external-*/configs/*.defconfig
   git commit -m "config: Enable dropbear SSH server"
   ```

4. **定期清理构建缓存**：
   ```bash
   ./br2w clean      # 清理当前板子
   rm -rf out/       # 清理所有板子
   ```

### 常见错误

1. **忘记 save，配置丢失**：
   ```bash
   ./br2w menuconfig  # 修改了配置
   ./br2w clean       # 直接清理，配置丢失！

   # 正确做法：
   ./br2w menuconfig
   ./br2w save        # 先保存！
   ./br2w clean
   ```

2. **直接修改 .config**：
   ```bash
   # 错误：
   vim out/myboard/.config     # 构建时会被覆盖

   # 正确：
   ./br2w menuconfig           # 通过界面修改
   ./br2w save                 # 保存到 defconfig
   ```

## 🔍 故障排查

### Buildroot 找不到

**错误**：`ERROR: Buildroot dir not found: ./buildroot-2024.05`

**解决**：
```bash
# 方案 1: 自动下载
BR_VER=2024.05 ./br2-bootstrap demo board --fetch

# 方案 2: 指定已有目录
BR_DIR=/path/to/buildroot ./br2-bootstrap demo board

# 方案 3: 手动下载
wget https://buildroot.org/downloads/buildroot-2024.05.tar.gz
tar xf buildroot-2024.05.tar.gz
./br2-bootstrap demo board
```

### 编译失败

```bash
# 查看详细错误信息
./br2w build 2>&1 | tee build.log

# 清理后重试
./br2w clean
./br2w init
./br2w build
```

### menuconfig 显示错误架构

**问题**：打开 menuconfig 显示的是 x86，而不是 ARM

**原因**：忘记先 `init`

**解决**：
```bash
./br2w init        # 必须先加载 defconfig
./br2w menuconfig  # 然后才能配置
```

## 🤝 贡献

欢迎贡献代码！

## 📄 开源协议

MIT License - 详见 [LICENSE](LICENSE) 文件

## 🙏 致谢

本工具灵感来源于 Buildroot 官方的 BR2_EXTERNAL 机制，旨在简化日常开发流程。

---

## 📮 联系方式

- **项目主页**：https://github.com/hankerpotato/br2w
- **问题反馈**：https://github.com/hankerpotato/br2w/issues
- **讨论交流**：https://github.com/hankerpotato/br2w/discussions

## 💡 核心理念

**用一个简单的工具，解决 Buildroot 多版本管理的复杂问题，让开发者专注于产品本身！**

两步走：
1. **br2-bootstrap**：初始化项目结构（一次性）
2. **br2w**：日常开发全流程（每天使用）

记住：**一次初始化，终身 br2w！** 🚀
