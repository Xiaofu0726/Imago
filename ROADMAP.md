# Imago Fork 开发路线图

本项目基于 [versescribe/Imago](https://github.com/versescribe/Imago)（基准版本 `0.0.1`，原版 Release x64 `Imago.exe` 体积 **631 KB / 646,144 字节**）进行个人增强，坚持 C++20 + Win32 原生轻量化路线。

## 阶段零：项目初始化与基准建立（已完成）

- [x] Fork 仓库至 `Xiaofu0726/Imago`，配置 `origin` 与 `upstream`（禁止推送 `upstream`）
- [x] 配置本地 MSVC 2022 Build Tools + CMake + Windows SDK 编译环境
- [x] 编译原版 Release x64 并通过全部核心测试（`imago_core`、`imago_updates`）
- [x] 记录原版 EXE 体积基准：**646,144 字节（631 KB）**
- [x] 完善 `README.md`、`AGENTS.md`、`ROADMAP.md`、`CHANGELOG.md`、`docs/BUILD.md`、`docs/ARCHITECTURE.md`

## 第一阶段：截图交互优化（参考微信 Windows 桌面版习惯）

### 1.1 系统托盘与启动体验（分支：`feature/screenshot-ux`）
- [ ] 支持设置「启动时最小化到托盘（不显示主窗口）」
- [ ] 支持托盘图标**左键单击**立即触发默认动作（原版仅双击触发截图）
- [ ] 支持在设置中配置托盘左键默认行为（区域截图 / 显示主窗口 / 视频录制 / GIF 录制）
- [ ] 保持单实例运行、右键菜单、Explorer 重启恢复与可选开机自启

### 1.2 截图选区与完成体验（分支：`feature/screenshot-ux`）
- [ ] 支持**双击选区**完成截图：自动合成标注并复制到剪贴板、关闭浮层并恢复原前台窗口焦点
- [ ] 确认 `Esc` 取消不破坏原有剪贴板，`Enter` / `Ctrl+C` / `Ctrl+S` / `Ctrl+Z` / `Ctrl+Y` 行为一致
- [ ] 保持多显示器、负坐标、Per-Monitor V2 DPI 与窗口吸附体验

### 1.3 自定义全局快捷键（分支：`feature/custom-hotkeys`）
- [ ] 新增全局快捷键项：**GIF 录制**（建议默认 `Alt+G`）、**视频录制**（建议默认 `Alt+R`）
- [ ] 兼容原版截图快捷键（`Ctrl+Alt+A`）与贴图快捷键（`Ctrl+Alt+P`），并支持自由修改（如 `Alt+Q`）
- [ ] 支持单独关闭/清空某项快捷键
- [ ] 支持设置页「恢复默认设置」按钮
- [ ] 保持快捷键录制、冲突检测、立即生效与 `settings.ini` 持久化

### 1.4 标注工具扩展（分支：`feature/annotation`）
- [ ] 基于现有 `AnnotationDocument` 与 Direct2D 绘制管线扩展：
  - [ ] 直线（`Line`）
  - [ ] 自由画笔（`Freehand`）
  - [ ] 自动编号（`AutoNumber`，1/2/3… 递增圆标）
  - [ ] 常用图标（对勾、叉号、感叹号）
- [ ] 保持颜色、线条粗细、文字大小调节与撤销/重做一致

## 第二阶段：GIF 动图录制（分支：`feature/gif-recording`）

复用现有 `src/recording*.cpp` 区域选择、WGC 采集、录制边框、控制面板与文件剪贴板架构：

- [ ] 入口与模式切换：快捷键、托盘菜单与选区工具栏支持进入 GIF 录制模式
- [ ] 录制控制：开始、暂停、继续、停止、取消、录制前倒计时、鼠标指针录制开关、录制时长显示
- [ ] 参数配置：帧率（5 / 10 / 15 / 20 / 25 FPS）、输出尺寸缩放、压缩质量、颜色数量、循环播放
- [ ] 编码方案评估与实现：优先评估 Windows WIC 原生 GIF 编码或轻量 MIT/公共领域单头文件编码器（如 `msf_gif`），采用流式编码或临时文件，禁止在内存中堆积长时原始帧，不捆绑 FFmpeg
- [ ] 录制后处理：完成后预览、另存为 `.gif`、通过 `CF_HDROP` 文件列表格式复制到剪贴板（保留动画）、打开文件所在目录

## 明确暂不开发的功能

- 不集成任何 AI Agent（不自动插入 Orca/Codex、不自动粘贴到其他应用、不模拟键盘输入、不识别 AI 窗口、不调用 AI 模型、不上传云端）。
- 普通截图完成后仅复制到系统剪贴板，由用户自行决定粘贴目标。

## 体积与性能跟踪

| 阶段 | 版本 / 分支 | Release x64 `Imago.exe` 大小 | 备注 |
| :--- | :--- | :--- | :--- |
| 基准 | `main` (v0.0.1 原版) | 646,144 字节 (631 KB) | MSVC 19.44, WinSDK 10.0.26100 |
