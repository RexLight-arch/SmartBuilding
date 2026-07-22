# SmartBuilding

An embedded Linux smart access-control and video intercom system built on the Allwinner T113 SoC.

The project models a two-terminal building entrance scenario: an outdoor access terminal handles identity verification and doorbell events, while an indoor or management terminal provides live video, two-way audio, remote control, and status feedback.

## Key Features

- Local face authentication with OpenCV Haar cascade detection and LBPH recognition
- Fingerprint enrollment and 1:N matching through a serial fingerprint module
- Password-based access control implemented with Qt Widgets
- V4L2 camera capture with MMAP buffers and MJPEG frames
- Low-latency UDP video transport with a latest-frame-first policy
- Full-duplex audio intercom using ALSA capture and playback
- GPIO-based doorbell input and relay door-lock control through libgpiod
- Multithreaded separation of UI, capture, recognition, streaming, and audio tasks

## Technology Stack

| Area | Technologies |
| --- | --- |
| Platform | Allwinner T113, Embedded Linux |
| Languages | C++, C |
| GUI | Qt 5, Qt Widgets, Qt Designer, QtConcurrent |
| Computer vision | OpenCV, Haar cascade, LBPH |
| Video | V4L2, MMAP, MJPEG, UDP |
| Audio | ALSA, UDP |
| Device interfaces | QSerialPort, GPIO, libgpiod |
| Concurrency | QThread, pthread, QtConcurrent |

## System Architecture

```text
Camera -------- V4L2 / MMAP ----+
Fingerprint --- QSerialPort -----+
Doorbell/Lock - GPIO/libgpiod ----+--> T113 + Linux + Qt --> TCP/UDP --> Indoor terminal
Mic/Speaker --- ALSA ------------+
Face Engine --- OpenCV -----------+
```

The application is divided into presentation, authentication, device-control, and audio/video communication layers. Time-consuming operations run outside the GUI event loop and publish results back to the interface through Qt signals and slots.

## Engineering Highlights

### Camera pipeline

The camera module uses the V4L2 streaming API and memory-mapped buffers instead of repeated blocking reads. The main sequence is:

```text
VIDIOC_REQBUFS -> VIDIOC_QUERYBUF -> mmap
-> VIDIOC_QBUF -> VIDIOC_STREAMON
-> VIDIOC_DQBUF -> process frame -> VIDIOC_QBUF
```

MJPEG frames are passed to the preview and transport stages. When the consumer cannot keep up with the camera, stale frames are discarded so that real-time viewing is not replaced by an ever-growing delay.

### Fingerprint protocol

The fingerprint module is connected through `QSerialPort` at 57600 baud, 8N1. The implementation handles command construction, checksum calculation, acknowledgements, enrollment, and 1:N identification.

### Audio intercom

Capture and playback run in separate ALSA threads. Audio is packetized in 20 ms units and transported over UDP. Buffered stale packets are cleared when playback starts to reduce accumulated latency.

## Measured Results

The following values were recorded in the project integration environment. Results vary with camera hardware, network conditions, compiler options, and board load.

| Metric | Result |
| --- | --- |
| Single-frame capture latency | Reduced from about 520 ms to 130 ms |
| End-to-end video latency | About 220 ms on the test LAN |
| Audio latency | About 128 ms |

## Repository Layout

```text
.
└── smartpronew/
    ├── camera/        # V4L2 capture and video transport
    ├── managers/      # Face, fingerprint, password, and audio managers
    ├── pcm/           # Audio prompt resources
    ├── pics/          # UI assets
    ├── *.ui           # Qt Designer forms
    └── smartpro.pro   # qmake project
```

## Build and Deployment

### Prerequisites

- A Linux SDK and cross-compilation toolchain for the target T113 board
- Qt 5 with the required Widgets, Network, SerialPort, and Concurrent modules
- OpenCV
- ALSA development libraries
- libgpiod

### Configuration

Before building, update the following items for the target board:

- Include paths, library paths, and toolchain settings in `smartpronew/smartpro.pro`
- Device and server addresses in `smartpronew/widget.h`
- Camera, serial-port, GPIO, audio-device, and face-model paths

### Build

Open `smartpronew/smartpro.pro` in Qt Creator or build it with the target qmake toolchain. Deploy the executable together with the required shared libraries and resource directories such as `pcm` and `pics`.

## Current Limitations

- Haar/LBPH authentication does not provide production-grade liveness detection.
- The custom UDP media transport prioritizes low latency and does not provide the reliability or congestion control of RTP/WebRTC.
- Hardware paths and GPIO assignments are board-specific and must be adapted for other platforms.
- Production deployment should add credential hashing, access control, encrypted transport, audit logs, and fault recovery.

## Project Scope

This repository is a portfolio and engineering-prototype project. It demonstrates embedded Linux application development, device integration, multithreaded Qt design, multimedia processing, and end-to-end hardware/software debugging.
