# 基于全志 T113 的可视化智慧楼宇系统

运行在全志 T113 Linux 平台上的嵌入式智慧楼宇终端。项目围绕智能门禁与可视对讲场景，集成人脸、指纹、密码认证，摄像头采集，音视频通信，GPIO 门锁控制和触摸屏交互。

## 项目亮点

- 基于 Qt/C++ 构建适配嵌入式触摸屏的可视化交互界面。
- 通过 V4L2 + mmap 采集 MJPEG 摄像头数据，并提供 UDP 视频传输能力。
- 集成 OpenCV Haar/LBPH 人脸检测与识别流程。
- 封装串口指纹模块，实现指纹注册、识别及状态反馈。
- 基于 TCP/UDP 与 ALSA 实现呼叫信令、音频收发和可视对讲。
- 使用 libgpiod 控制门锁等外设，并通过多线程避免阻塞 UI。

## 系统架构

```text
摄像头 ─ V4L2 ─┐
指纹模块 ─ UART ├─ T113 + Linux + Qt ─ TCP/UDP ─ 管理/对讲终端
门锁外设 ─ GPIO ┤
麦克风/扬声器 ─ ALSA ┘
```

## 技术栈

`C++` · `Qt Widgets` · `Linux` · `Allwinner T113` · `OpenCV` · `V4L2` · `ALSA` · `libgpiod` · `TCP/UDP` · `SerialPort` · `POSIX Thread`

## 功能模块

- 人脸识别与人员注册
- 指纹识别与录入
- 密码开门
- 本地摄像头预览
- 实时音视频对讲
- 门锁 GPIO 控制
- 日期时间与状态可视化

## 目录说明

```text
smartpronew/
├─ camera/       # V4L2 摄像头与 UDP 视频服务
├─ managers/     # 人脸、指纹、密码、音频管理
├─ pcm/          # 设备语音提示资源
├─ pics/         # UI 图片资源
├─ *.ui          # Qt Designer 界面
└─ smartpro.pro  # qmake 工程文件
```

## 构建与部署

1. 准备 T113 Linux 交叉编译环境和适配目标板的 Qt。
2. 安装或交叉编译 OpenCV、ALSA、libgpiod。
3. 修改 `smartpronew/smartpro.pro` 中的 SDK、头文件和库路径。
4. 修改 `smartpronew/widget.h` 中的服务端与设备 IP。
5. 根据目标板调整摄像头、串口、GPIO 和人脸模型路径。
6. 使用 Qt Creator 或 qmake 构建，并将程序及 `pcm` 资源部署到目标板。

## 工程说明

仓库保留了硬件联调代码和设备路径，默认密码仅用于演示，正式产品应改为持久化加盐哈希并关闭敏感调试日志。

