# HCMUT — CO2003 Data Structures & Algorithms

> Coursework portfolio for **CO2003 — Data Structures & Algorithms**
> Ho Chi Minh City University of Technology (HCMUT)

<!-- ![C++](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square&logo=c%2B%2B)
![Course](https://img.shields.io/badge/Course-CO2003-orange?style=flat-square) -->

---

## 📚 Semester 232 (2023–2024) — kNN MNIST Classification

| # | Topic | Data Structure | Folder |
|---|---|---|---|
| 1 | MNIST kNN Classification | Linked List | [`hk232/assignment-1-knn-list/`](hk232/assignment-1-knn-list/) |
| 2 | MNIST kNN Classification | k-D Tree | [`hk232/assignment-2-knn-kdtree/`](hk232/assignment-2-knn-kdtree/) |

## 📚 Semester 243 (2024–2025) — Text Buffer

| # | Topic | Data Structure | Score | Folder |
|---|---|---|---|---|
| 1 | Simple Text Buffer | Doubly Linked List | **9.94 / 10** | [`hk243/assignment-1-text-buffer-list/`](hk243/assignment-1-text-buffer-list/) |
| 2 | Simple Text Buffer | Rope (AVL-balanced) | **93.70 %** | [`hk243/assignment-2-text-buffer-rope/`](hk243/assignment-2-text-buffer-rope/) |

Each subfolder is self-contained with its own README, source code, and docs.

---

## 📁 Repository Layout

```
hcmut-co2003-dsa/
├── hk232/                                  # Semester 232 (2023–2024)
│   ├── assignment-1-knn-list/              # kNN with Linked List
│   │   ├── source/                         # kNN.{cpp,hpp}, main.{cpp,hpp}, mnist.csv
│   │   ├── docs/                           # Assignment spec (EN + VI)
│   │   └── README.md
│   └── assignment-2-knn-kdtree/            # kNN with k-D Tree
│       ├── source/                         # kDTree.{cpp,hpp}, Dataset.hpp, main.{cpp,hpp}
│       ├── docs/                           # Assignment spec (EN + VI)
│       └── README.md
├── hk243/                                  # Semester 243 (2024–2025)
│   ├── assignment-1-text-buffer-list/      # TextBuffer with Doubly Linked List
│   │   ├── source/                         # TextBuffer.{cpp,h}, main.{cpp,h}, utils.h
│   │   ├── test/                           # Test drivers
│   │   ├── docs/                           # Changelog, brief README
│   │   ├── edge-cases/                     # Edge-case write-ups
│   │   ├── assignment-requirement/         # Lab spec (v1.1 + v1.2)
│   │   └── README.md
│   └── assignment-2-text-buffer-rope/      # TextBuffer with Rope (AVL)
│       ├── source/                         # RopeTextBuffer.{cpp,h}, main.{cpp,h}
│       ├── docs/                           # Lab spec, Rope reference
│       ├── notes/                          # Implementation notes, complexity analysis
│       ├── initial_template/               # Teacher-provided starter files
│       └── README.md
└── README.md
```

## 🛠️ Build (per assignment)

```bash
# HK232 — Assignment 1
cd hk232/assignment-1-knn-list/source
g++ -o main main.cpp kNN.cpp -I . -std=c++17 && ./main

# HK232 — Assignment 2
cd hk232/assignment-2-knn-kdtree/source
g++ -o main main.cpp kDTree.cpp -I . -std=c++17 && ./main

# HK243 — Assignment 1
cd hk243/assignment-1-text-buffer-list/source
g++ -o main main.cpp TextBuffer.cpp -I . -std=c++17 && ./main

# HK243 — Assignment 2
cd hk243/assignment-2-text-buffer-rope/source
g++ -o main main.cpp RopeTextBuffer.cpp -I . -std=c++17 && ./main
```

<!-- ## 👤 Author

**Nguyễn Quang Vinh** — HCMUT, Khoa Khoa học và Kỹ thuật Máy tính
GitHub: [@NgqvngVinh](https://github.com/NgqvngVinh) -->
