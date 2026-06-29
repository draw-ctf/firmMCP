---

name: Identify_routing_function

description: 用于从固件中识别和定位路由函数的技能。当需要分析固件如何处理外部输入（如网络请求、硬件输入等）并将其路由到相应的处理函数时使用此技能。特别适用于路由器、IoT 设备固件的安全分析。

---

# Instructions

该技能帮助安全研究人员从固件中识别和定位路由函数。以下是实用的分析步骤：

## 1. 识别固件的工作模式与数据流
- **目标**：了解固件的输入源、数据流和整体工作模式，以便定位路由函数。
- **步骤**：
  - 确定固件的输入来源（HTTP请求、UDP/TCP数据包、串口通信、GPIO输入等）
  - 追踪数据流路径，理解固件如何根据外部输入进行处理
  - 识别固件类型：Web服务器型、协议栈型、裸机控制型

## 2. 查找 HTTP/Web 请求处理函数
- **目标**：在路由器固件中，Web接口是最常见的路由入口
- **关键函数模式**：
  - 字符串搜索：`http`, `cgi`, `asp`, `form`, `submit`, `login`
  - 函数命名：`*_asp`, `*_cgi`, `*_handler`, `*_proc`
  - 常见路由函数：`do_ccs_cgi`, `web_excute`, `form_*`, `auth_*`
- **分析技巧**：
  - 使用 `strings` 或 `grep` 搜索敏感字符串
  - 在反编译代码中查找 `strcmp`, `strstr` 等字符串比较函数

## 3. 查找网络数据包处理函数
- **目标**：识别处理网络原始数据包的路由函数
- **关键函数**：
  - 原始套接字：`socket(PF_INET, SOCK_RAW, ...)`, `recvfrom`, `recvmsg`
  - 数据包捕获：`pcap_loop`, `pcap_next`, `libpcap` 相关函数
  - 协议解析：`ip_hdr`, `tcp_hdr`, `udp_hdr`, `parse_*packet`
- **常见处理点**：
  - 端口监听函数（如 80, 443, 8080, 53 等）
  - VPN/隧道数据处理函数

## 4. 分析固件初始化流程
- **目标**：检查固件启动过程中的初始化代码，查找路由逻辑的配置
- **步骤**：
  - 查找固件入口点（`_start`, `main`, `entry`）
  - 分析网络初始化：`ifconfig`, `setockopt`, `bind`, `listen`
  - 寻找路由表初始化或配置文件解析
- **调试技巧**：
  - 在 QEMU 中设置断点，跟踪网络监听启动过程

## 5. 跟踪函数调用链
- **目标**：使用调用图和堆栈跟踪定位路由函数
- **工具使用**：
  - **Ghidra**：Function Graph, Call Tree
  - **IDA Pro**：Xrefs, Flow Chart
  - **Binary Ninja**：Linear Disassembly, Call Graph
- **识别要点**：
  - 高度中心化的函数（被多处调用）
  - 频繁调用的函数
  - 包含大量 switch/case 或跳转表的函数

## 6. 查找跳转表和函数指针
- **目标**：寻找通过跳转表或函数指针分发请求的路由函数
- **分析位置**：
  - `.data` 段：函数指针数组
  - `.rodata` 段：字符串与指针映射表
  - 全局变量：URL 路径与处理函数的映射
- **识别特征**：
  - `void (*handler)(void)` 类型的函数指针数组
  - `struct { char *path; void (*func)(); }` 类型的路由表

## 7. 分析 CGI/ASP 请求处理
- **目标**：路由器固件中常见的 CGI/ASP 接口路由
- **常见模式**：
  ```
  - formLogin -> /cgi/login 处理认证
  - formWan -> /cgi/Wan 处理WAN设置
  - formWifi -> /cgi/WiFi 处理WiFi设置
  - formStat -> /cgi/Status 获取状态信息
  ```
- **分析步骤**：
  1. 搜索 "cgi" 或 "asp" 字符串
  2. 查找处理函数注册位置
  3. 分析表单参数解析逻辑

## 8. 认证机制识别 (重点)

### 8.1 认证检查点识别
- **目标**：识别固件中的认证检查函数，确定哪些路由需要认证
- **关键函数模式**：
  - 认证函数：`auth_*`, `check_*`, `verify_*`, `session_*`
  - Cookie/Session处理：`get_cookie`, `set_session`, `validate_session`
  - 密码验证：`check_password`, `verify_pwd`, `auth_login`
- **字符串特征**：
  - `"admin"`, `"password"`, `"username"`, `"login"`
  - `"session"`, `"cookie"`, `"auth"`, `"token"`
  - `"Authorization"`, `"Basic"`

### 8.2 认证绕过分析
- **目标**：分析认证函数实现，查找潜在绕过点
- **常见漏洞模式**：
  - 空指针绕过：`if (session == NULL) return 0;`
  - 硬编码密码：后门账户
  - 弱随机数：session可预测
  - SQL注入：认证查询绕过
- **分析技巧**：
  1. 追踪 `Authorization` 头解析
  2. 分析 session 生成算法
  3. 查找 NVRAM 中的配置认证

### 8.3 认证级别分类
- **无需认证**：静态页面、CSS、JS、公开状态页
- **普通认证**：需要登录的用户功能
- **管理员认证**：系统配置、固件升级
- **无认证访问**：未检查认证的API

## 9. 利用日志和调试信息
- **目标**：通过日志追踪路由函数的执行路径
- **常用日志函数**：
  - `printf`, `syslog`, `log_msg`, `debug`
  - NVRAM 变量读取（配置相关）
- **启用调试**：
  - 检查固件中的调试开关
  - 修改 NVRAM 启用 verbose 日志

---

## 输出格式

### 路由表输出

```json
{
  "routing_table": {
    "address": "0xXXXXXX",
    "entry_size": 8,
    "entries": [
      {
        "url": "/goform/xxx",
        "handler": "0xXXXXXX",
        "method": "GET|POST",
        "auth_required": true,
        "auth_level": "none|user|admin"
      }
    ]
  }
}
```

### 认证信息输出

```json
{
  "authentication": {
    "session_mechanism": "cookie|token|basic",
    "session_check_functions": [
      {
        "name": "check_session",
        "address": "0xXXXXXX",
        "parameters": "session_id"
      }
    ],
    "auth_bypass_points": [
      {
        "handler": "0xXXXXXX",
        "url": "/api/info",
        "issue": "no_auth_check"
      }
    ],
    "hardcoded_credentials": [
      {
        "username": "admin",
        "password": "admin"
      }
    ],
    "nvram_auth_config": {
      "http_username": "admin",
      "http_password": "password"
    }
  }
}
```

### 完整输出

```json
{
  "routing_table": {
    "address": "0x404000",
    "entry_size": 12,
    "entries": [
      {
        "url": "/cgi/login",
        "handler": "0x401000",
        "method": "POST",
        "auth_required": false,
        "auth_level": "none"
      },
      {
        "url": "/cgi/WiFi",
        "handler": "0x402000",
        "method": "POST",
        "auth_required": true,
        "auth_level": "user"
      },
      {
        "url": "/cgi/admin",
        "handler": "0x403000",
        "method": "POST",
        "auth_required": true,
        "auth_level": "admin"
      }
    ]
  },
  "authentication": {
    "session_mechanism": "cookie",
    "session_check_functions": [
      {
        "name": "check_login_session",
        "address": "0x401500",
        "parameters": "cookie_value"
      },
      {
        "name": "verify_admin",
        "address": "0x401600",
        "parameters": "session, level"
      }
    ],
    "auth_bypass_points": [
      {
        "handler": "0x404000",
        "url": "/cgi/get_status",
        "issue": "missing_auth_check"
      }
    ]
  }
}
```

---

## Example Usage

### 场景：分析路由器 Web 接口路由

```bash
# 1. 使用 Binwalk 提取固件
binwalk -e firmware.trx

# 2. 查找 httpd 二进制文件
find . -name "httpd" -o -name "webs" -o -name "goahead"

# 3. 在 Ghidra 中加载，搜索关键字符串
# 搜索: cgi, asp, form, login, /cgi/

# 4. 查找字符串引用，分析处理函数
# 典型模式:
# - "/cgi/%s" -> sprintf -> handler_function
# - strcmp(path, "/cgi/login") -> je handler_login

# 5. 分析函数调用链
# main -> init_web -> register_handlers -> handle_request
```

### 场景：识别认证绕过

```c
// 典型的认证检查函数
int check_auth(char *session_id, int level) {
    if (session_id == NULL) {
        return 0;  // 可绕过：空session通过
    }
    
    char *stored = get_session(session_id);
    if (stored == NULL) {
        return 0;  // 可绕过：无效session通过
    }
    
    return verify_level(stored, level);
}

// 路由函数中的认证调用
void handle_wifi_settings(request *req) {
    if (!check_auth(req->cookie, USER_LEVEL)) {
        send_error(403);  // 需要认证
        return;
    }
    // 处理请求...
}
```

### 场景：提取硬编码密码

```bash
# 搜索密码字符串
strings httpd | grep -i password
strings httpd | grep -i "admin"

# 在Ghidra中搜索
# 搜索: "admin", "password", 0x404000 (常见密码存储地址)
```

---

## 常用工具与技巧

| 工具 | 用途 | 关键功能 |
|------|------|---------|
| Ghidra | 静态分析 | String search, Function graph, Call references |
| IDA Pro | 高级调试 | Hex-Rays, Windbg, Remote debugging |
| Binwalk | 固件提取 | -e 自动提取，-A 指令分析 |
| Radare2 | 命令行分析 | aaa, afl, axt, is |
| Qiling | 动态仿真 | unicorn-based, symbol execution |
| FirmAE | 动态分析 | 自动化固件模拟运行 |

---

## 常见路由器固件路由函数示例

- **华硕 (ASUS)**: `do_ccs_cgi`, `httpd`
- **Linksys**: `apply_cgi`, `luci`
- **D-Link**: `cgibin`, `proc.cgi`
- **TP-Link**: `tphttpd`, `form_*`
- **Netgear**: `www_*`, `setup.cgi`

---

## 快速定位技巧

1. **搜索入口函数**: 查找 `main` -> `httpd_main` / `server_main`
2. **字符串分析**: `strings binary | grep -E "cgi|asp|form|path"`
3. **函数指针追踪**: 查找 `.got.plt` / `.data` 段的函数指针
4. **网络端口监听**: `netstat` 或反编译中搜索 `bind`, `listen`
5. **认证函数定位**: 搜索 `auth`, `session`, `cookie`, `login`
6. **认证绕过检查**: 分析 NULL 检查、硬编码、弱算法
