# 🧬 Game of Life – with Bacteria, Neural Brains & PyTorch

A GPU-accelerated evolutionary simulation built with **SDL3**, **C++**, and **LibTorch**.
Tiny bacteria explore, learn, split, mutate, and evolve neural networks in real-time.

![Screenshot](./docs/screenshoooooott.png)

> This project was inspired by Brotcrunsher’s **EvoNet**:
[https://www.youtube.com/watch?v=NNbyiXTAOkM](https://www.youtube.com/watch?v=NNbyiXTAOkM)


---

## ✨ Features

* 🧠 **Neural brain per bacterium (LibTorch / PyTorch C++ API)**
* 🔄 **Evolution** through mutation, splitting, and generations
* 🍃 **Procedural world** (Perlin noise): water, sand, grass, stone
* 🏃 **Behavior system**: movement, feeding, energy, survival
* 🧬 **Genetic variation**: real-time neural weight & bias mutation
* 🖼 **SDL3 renderer** (pixel-based)
* ⚡ **GPU acceleration** (ROCm on AMD GPUs)
* 🐧 **Linux-first** (developed & tested on Arch Linux)

---

## 🖥️ Tested On

**My system specs:**

* Arch Linux (6.17.7-arch1-1), Wayland (GNOME 49)
* ASRock B450M Pro4 R2.0
* AMD Ryzen™ 7 2700X (8 cores / 16 threads)
* 16 GB RAM
* AMD Radeon™ RX 7900 XTX

Project primarily targets **Linux + AMD ROCm**, but CPU-only builds should work everywhere.

---

## 🚀 Build & Run

> Currently tested only on **Arch Linux**, **AMD GPUs**, **ROCm**, and **AMD CPUs**.

### 🔧 Dependencies

You need:

* **C++ compiler:** clang or gcc
* **CMake ≥ 3.22**
* **SDL3 + SDL_ttf** (!!! auto-fetched by CMake if missing)
* **PyTorch C++ (LibTorch) 2.9.1** — ROCm build recommended for AMD GPUs

---

## 📦 Install LibTorch (PyTorch C++ API)

Download LibTorch here:

[https://pytorch.org/](https://pytorch.org/)

Choose:

* LibTorch
* C++
* Version **2.9.1**
* **ROCm** (for AMD GPU acceleration) or **CPU** version if needed

Extract LibTorch so your folder structure looks like:

```
project-root/
├─ libtorch/
│  ├─ bin/
│  ├─ include/
│  ├─ lib/
│  └─ share/
├─ src/
└─ CMakeLists.txt
```

**Important:** The folder must be named exactly **libtorch** and placed at the project root.

---

## 🛠️ Build Instructions

Inside the project directory:

### 1️⃣ Create build folder

```
cmake -S . -B build
```

### 2️⃣ Build

```
cmake --build build -j
```

### 3️⃣ Run

```
./build/game_of_life
```

---

## 🎮 Controls

| Key             | Action                |
| --------------- | --------------------- |
| **Space**       | Spawn a new bacterium |
| **Esc / Close** | Quit the program      |

---

## 🧬 How Evolution Works

Each bacterium has a small neural network (7 → 16 → 16 → 4):

* eat
* turn
* forward
* split

When a bacterium **splits**:

* a new bacterium is created
* its brain is copied
* selective mutation is applied (Gaussian noise)
* the generation counter increases
* energy is divided between parent and child

Over time, this creates a small Darwinian ecosystem.

---

## 🗺️ World

The world is generated using **Perlin Noise**:

* 0 → water
* 1 → sand
* 2 → grass (food)
* 3 → stone

Grass regrows dynamically.

---

## 💻 GPU Support

The project uses **ROCm** for AMD GPU acceleration.

If PyTorch detects a supported GPU:

CUDA available? 1
Using device: CUDA/HIP

…then neural evaluations run automatically on the GPU. (TODO, not yet realy)

---

## 📜 License

Copyright 2025 Christopher R. Jäger (Jaeger)

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the “Software”), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

---

## Ideas:

* new behaviors
* eating each other
* larger or deeper neural networks
* shader-based rendering
* improved evolutionary dynamics
* WebAssembly build
* population visualization

---

Enjoy watching these tiny artificial life forms evolve!
