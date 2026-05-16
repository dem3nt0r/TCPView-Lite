# TCPView-Lite

![Windows](https://img.shields.io/badge/platform-Windows-blue)
![C++](https://img.shields.io/badge/language-C++-blue)
![License](https://img.shields.io/badge/license-MIT-green)

A lightweight real-time TCP connection monitor for Windows built using Win32 API.

Inspired by Sysinternals TCPView.

---

## 🚀 Features

- Real-time TCP connection monitoring
- Displays Local / Remote IP and Port
- Process ID tracking
- Lightweight Win32 GUI (ListView)
- Snapshot-based update engine
- Auto refresh every 2 seconds

---

## ⚙️ Build Requirements

- Visual Studio 2019 / 2022
- Windows SDK 10+
- C++17 compatible compiler (optional)

---

## 🛠 Build Instructions

1. Open `TCPView.sln`
2. Select `x64 Debug` or `Release`
3. Build Solution (Ctrl + Shift + B)
4. Run executable

---

## 📦 Tech Stack

- Win32 API (GUI)
- IP Helper API (`GetExtendedTcpTable`)
- Winsock2
- C++

---

## 📌 Notes

This project is intended for learning purposes and demonstrates how TCP connection monitoring works on Windows.

It does not use kernel-level drivers or advanced packet inspection.

---

## 📄 License

This project is licensed under the MIT License.