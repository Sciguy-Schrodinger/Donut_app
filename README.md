# 🍩 3D ASCII Donut

A real-time 3D ASCII art renderer built with **C++**.  
Watch a spinning donut rotate in your terminal using only characters!

---

## 🎮 Features

- **3D torus rendering** — a donut rendered entirely in ASCII
- **Real-time rotation** — spins continuously in 3D
- **Lighting simulation** — luminance-based shading
- **Terminal-based** — runs entirely in the command line
- **Smooth animation** — updates at ~60 FPS
- **Colorless display** — uses ASCII characters for shading

---

## 🛠️ Technologies Used

- **C++** — core logic
- **Standard Library** — no external dependencies

---

## 🚀 How to Run

### Requirements

No dependencies — runs on any system with a C++ compiler.

### Compile

bash
g++ -o donut donut.cpp -std=c++11

### Run

./donut

🧠 How It Works

  1.  Torus geometry — points on a donut are generated using parametric equations

  2.  3D rotation — rotation matrices applied to the torus

  3.  Projection — 3D points are projected to 2D screen coordinates

  4.  Depth buffering — ensures correct occlusion

  5.  Shading — luminance is mapped to ASCII characters (. ~ : ; = ! * # $ @)

  6.  Animation — the angle continuously increases, creating a spinning effect
