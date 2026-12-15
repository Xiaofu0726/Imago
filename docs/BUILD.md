# Imago 构建指南

## 环境要求

- **操作系统**：Windows 10 2004+ / Windows 11 (x64)
- **编译器**：Visual Studio 2022（或 Visual Studio 2022 Build Tools），需安装：
  - 「使用 C++ 的桌面开发」工作负载（`Microsoft.VisualStudio.Workload.VCTools`）
  - C++ CMake 工具组件（`Microsoft.VisualStudio.Component.VC.CMake.Project`）
  - Windows 10/11 SDK（10.0.22621 或更高版本；本机已验证 `10.0.26100.0`）

> 如本机尚未安装，可通过 `winget` 安装 Build Tools（如需代理请先设置 `HTTP_PROXY` / `HTTPS_PROXY`）：
> ```powershell
> winget install --id Microsoft.VisualStudio.2022.BuildTools --accept-package-agreements --accept-source-agreements --override "--quiet --wait --norestart --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.CMake.Project --includeRecommended"
> ```

## 构建命令

在项目根目录 `D:\Codes\Imago` 使用 PowerShell 执行：

```powershell
# 默认 Release x64 编译并打包到 dist/（不运行测试）
powershell -ExecutionPolicy Bypass -File .\tools\build.ps1

# Release x64 编译并运行核心无界面测试（imago_core、imago_updates）
powershell -ExecutionPolicy Bypass -File .\tools\build.ps1 -RunTests

# Debug 编译
powershell -ExecutionPolicy Bypass -File .\tools\build.ps1 -Configuration Debug
```

> 若 PowerShell 执行策略已允许本地脚本，可直接运行 `./tools/build.ps1`。

## 构建产物

- 可执行文件：`dist/Imago-<版本号>-windows-x64/Imago.exe`（同时复制一份到 `dist/Imago.exe`）
- 便携压缩包：`dist/Imago-<版本号>-windows-x64.zip`
- 校验文件：`dist/Imago-<版本号>-windows-x64.zip.sha256`

`build/` 与 `dist/` 已在 `.gitignore` 中忽略，请勿提交到仓库。

## 基准构建记录（2026-12-15）

- 编译器：MSVC 19.44.35230.0（VS 2022 Build Tools 17.14.47）
- Windows SDK：10.0.26100.0
- 测试结果：`imago_core`、`imago_updates` 全部通过（2/2）
- 原版 `Imago.exe` 体积：**646,144 字节（631 KB / 0.616 MB）**
