# SpinalHDL工程示例
=======================

此工程根据根据 [SpinalTemplateSbt](https://github.com/SpinalHDL/SpinalTemplateSbt) 和 [chisel-playground](https://github.com/OSCPU/chisel-playground) 修改而成，使用 Mill 作为构建工具，通过 Mill 进行构建的速度通常比使用 Sbt 要快得多 [(参考来源)](https://spinalhdl.github.io/SpinalDoc-RTD/master/SpinalHDL/Developers%20area/mill%20support.html)

## 文件内容

### 构建配置

| 文件 | 说明 |
|---|---|
| `build.sc` | Mill 构建定义，声明了 Scala / SpinalHDL 版本和模块配置 |
| `Makefile` | 顶层构建规则，提供 `make verilog` / `make sim` / `make wave` 等目标 |
| `.mill-version` | 锁定 Mill 版本，`./mill` 脚本会自动拉取对应版本 |

### 硬件源码 (`playground/`)

`playground` 是这个工程的 **SpinalHDL 项目名**，在 `build.sc` 和 `Makefile` 中统一配置。顶层模块名通过 `SPINAL_TOPNAME` 环境变量在 Makefile 中指定。

| 路径 | 说明 |
|---|---|
| `playground/src/` | 存放要生成 Verilog 的硬件源码（如 `Top.scala`） |
| `playground/test/` | SpinalHDL 仿真文件，利用 SpinalHDL 内置仿真器进行功能验证 |
| `playground/formal/` | 形式化验证文件，配合 SymbiYosys 使用 |
| `playground/vsrc/` | 黑盒例化时引用的外部 Verilog 文件 |
| `playground/Config.scala` | 工程配置文件，包含 `SpinalConfig` 和 `SpinalToVerilog` 入口 |

### Verilator 仿真 (`csrc/` `include/` `vsrc/`)

| 路径 | 说明 |
|---|---|
| `csrc/` | Verilator 仿真所用的 C/C++ 文件（激励、初始化等） |
| `include/` | Verilator 仿真所用的头文件 |
| `vsrc/` | 需要一同仿真验证的 Verilog 模块（主要为 SpinalHDL 黑盒模块的对应内容） |

### 生成文件（无需提交）

| 路径 | 说明 |
|---|---|
| `build/` | SpinalHDL 生成的 Verilog + Verilator 编译产物 |
| `out/` | Mill 构建缓存 |
  
## 安装教程
需要要安装以下所需环境：
* `Java JDK` - [SpinalHDL 官方推荐安装 JDK 17 (LTS)](https://spinalhdl.github.io/SpinalDoc-RTD/master/SpinalHDL/Getting%20Started/Install%20and%20setup.html)
  
  
  可通过包管理器直接安装 openjdk17：
  ```bash
  sudo apt install openjdk-17-jdk # Ubuntu
  yay -S jdk17-openjdk            # Arch Linux 
  ```
  手动安装：
  ```
  sudo apt-get update
  sudo apt-get install openjdk-17-jdk-headless curl git
  curl -fL "https://github.com/coursier/launchers/raw/master/cs-x86_64-pc-linux.gz" | gzip -d > cs
  chmod +x cs
  # should find the just installed jdk, agree to cs' questions for adding to your PATH
  ./cs setup
  source ~/.profile
  ```
* `verilator` - [Verilator 主页](https://www.veripool.org/verilator/)
  
  可通过包管理器直接安装（版本偏旧）：
  ```bash
  sudo apt-get install verilator   # Ubuntu
  yay -S verilator                 # Arch Linux
  ```
  官方推荐从源码安装：
  ```bash
  # 依赖（Ubuntu）
  sudo apt-get install git help2man perl python3 make autoconf g++ flex bison ccache
  sudo apt-get install libgoogle-perftools-dev libjemalloc-dev numactl perl-doc
  sudo apt-get install libgz  # Non-Ubuntu (ignore if gives error)
  sudo apt-get install libfl2 libfl-dev zlibc zlib1g zlib1g-dev liblz4 liblz4-dev # Ubuntu only (ignore if gives error)

  git clone https://github.com/verilator/verilator
  cd verilator
  unset VERILATOR_ROOT
  git pull              # 确保仓库最新
  git checkout stable   # 使用最新稳定版

  autoconf
  ./configure
  make -j `nproc`
  sudo make install
  ```
* `gtkwave` — [GTKWave 主页](https://gtkwave.sourceforge.net)
  
  可通过包管理器直接安装
  ```bash
  sudo apt-get install gtkwave  # Ubuntu
  yay -S gtkwave                # Arch Linux
  ```
  手动安装：先从官网下载安装包，然后进入对应文件夹
  ```bash
  #依赖包安装
  sudo apt-get install tcl8.5-dev
  sudo apt-get install tk8.5-dev
  sudo apt-get install gperf
  sudo apt-get install libgtk2.0-dev
  sudo apt-get install libcanberra-gtk-module
  #安装
  ./configure --with-tk=/usr/lib/tk8.5/ --with-tcl=/usr/lib/tcl8.5/
  make
  sudo make install
  ```
* `mill` - [Mill 主页](https://mill-build.org/mill/index.html)
  
  安装方式：
  ```bash
  curl -L https://repo1.maven.org/maven2/com/lihaoyi/mill-dist/1.1.7/mill-dist-1.1.7-mill.sh -o mill
  chmod +x mill
  ./mill version
  ```


### 常用命令

| 命令 | 说明 |
|---|---|
| `make verilog` | 用 SpinalHDL 编译硬件源码，生成 Verilog 文件到 `build/` 目录 |
| `make sim` | 生成 Verilog → Verilator 编译 → 运行仿真，控制台打印仿真结果 |
| `make wave` | 与 `sim` 相同，但额外开启波形记录，运行结束后自动打开 GTKWave 查看波形 |
| `make test` | 使用 SpinalHDL 内置仿真器进行功能验证（Scala 侧仿真，无需 Verilator，但这个没有经过验证，需要自行探索） |
| `make clean` | 删除 `build/`、`simulations/` 和根目录下的 `.v` 文件 |
| `make clean-all` | `make clean` + 删除 Mill 构建缓存 `out/` |

`make sim` 和 `make wave` 是独立的，选其一即可：

```bash
make sim              # 只看仿真结果（速度快）
make wave             # 需要波形调试时（产生 build/waveform.fst）
```
