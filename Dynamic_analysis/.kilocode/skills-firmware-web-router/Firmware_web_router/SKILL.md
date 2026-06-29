---

name: firmware-web-router

description: 固件Web路由表定位技能。定位路由函数，识别认证机制和潜在绕过点。

---

# Firmware Web Router Locator Skill

## Overview

此技能用于定位固件Web程序的路由表。

## 任务清单

1. 搜索关键词定位路由函数 (asp, cgi, /goform)
2. 解析路由表结构
3. 识别认证检查函数
4. 输出关键位置标识 (极简版)
5. 完成任务后直接结束

## 关键原则

仅输出路由转发函数地址，不传递完整路由表以节省token

## 输出格式

```json
{
  "router_handler": "0x0043f658",
  "route_type": "asp|cgi|/goform",
  "authentication": {
    "session_check_addr": "0x0044e740",
    "hardcoded_creds": ["admin:admin"],
    "auth_bypass": ["uri: /goform/xxx"]
  }
}
```
