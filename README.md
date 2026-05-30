# TouchBot

TouchBot是一个类似xx精灵的Android端辅助工具，通过编写lua脚本可实现Android的模拟点击，截屏，COR等功能。本项目是我于2020年开发，目前很多代码已经无法在高版本系统上工作，仅供学习参考。

---

## 🚀 核心机制

1. **特权进程模型（Client-Daemon）**：
   * 采用 `app_process` 启动高权限 Java 后台守护进程，拥有 Root 级别执行上下文，彻底突破普通 App 运行沙箱。
   * 客户端（UI 进程）与守护进程（Daemon 进程）之间通过 Unix 域套接字（Local Socket）在 Abstract 命名空间建立双向高效 IPC。

2. **高性能多轨触控注入**：
   * **系统级注入**：反射调用 Android 系统隐藏 API `InputManager.getInstance().injectInputEvent()`，模拟高拟真度多点触控与滑动。
   * **驱动级注入**：直接向 Linux 内核输入设备节点 `/dev/input/event*` 写入原始多点触控（Multi-touch）协议数据流，绕过系统 Framework 拦截。

3. **原生图色比对与计算机视觉**：
   * C++ 层直接读取并转换系统 Framebuffer，支持高速高保真屏幕像素抓取。
   * 内置高度优化的**多点模糊比色（Multi-Color Fuzzy Search）**与**模板图像匹配（Image Template Matching）**算法，完全在 native 层运行，响应时间达到毫秒级。

4. **端侧 OCR 文字识别**：
   * 集成轻量化端侧 **Tesseract OCR (`tess-two`)**，在 Lua 脚本中指定任意屏幕矩形区域即可实时进行文字分析与提取。

5. **Lua 脚本安全防护**：
   * 自定义 Lua `package.searchers` 加载器，拦截脚本读取流。
   * 支持加载自定义头部 `\x1bTbs` 的加密脚本，并在 native 内存中动态解密即开即释。
---


## 📄 开源许可证

本项目采用 **MIT License** 开源许可证，允许任何人在遵守署名的前提下，自由修改、分发或商业化使用本项目代码。

---
