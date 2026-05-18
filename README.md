# HCMUT — CO2003 Data Structures & Algorithms

> Coursework portfolio for **CO2003 — Data Structures & Algorithms**
> Ho Chi Minh City University of Technology (HCMUT), Semester 243 (2024–2025)

<!-- ![C++](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square&logo=c%2B%2B)
![Course](https://img.shields.io/badge/Course-CO2003-orange?style=flat-square)
![Semester](https://img.shields.io/badge/Semester-243-lightgrey?style=flat-square) -->

## 📚 Assignments

| # | Topic | Data Structure | Score | Folder |
|---|---|---|---|---|
| 1 | Simple Text Buffer | Doubly Linked List | **9.94 / 10** | [`assignment-1-text-buffer-list/`](assignment-1-text-buffer-list/) |
| 2 | Simple Text Buffer | Rope (AVL-balanced) | **93.70 %** | [`assignment-2-text-buffer-rope/`](assignment-2-text-buffer-rope/) |

Each subfolder is self-contained with its own README, source code, docs, and notes.

## 🛠️ Build (per assignment)

```bash
cd assignment-1-text-buffer-list/source
g++ -o main main.cpp TextBuffer.cpp -I . -std=c++17 && ./main

cd ../../assignment-2-text-buffer-rope/source
g++ -o main main.cpp RopeTextBuffer.cpp -I . -std=c++17 && ./main
```

## 📁 Repository Layout

```
hcmut-co2003-dsa/
├── assignment-1-text-buffer-list/
│   ├── source/                 # TextBuffer.{cpp,h}, main.{cpp,h}, utils.h
│   ├── test/                   # main2.cpp, main3.cpp (test drivers)
│   ├── docs/                   # Assignment changelog, brief README
│   ├── edge-cases/             # Edge-case write-ups (undo cursor, redo logic, test 83 fix)
│   ├── assignment-requirement/ # Lab spec (Markdown, v1.1 + v1.2)
│   └── README.md
└── assignment-2-text-buffer-rope/
    ├── source/                 # RopeTextBuffer.{cpp,h}, main.{cpp,h}, debug drivers
    ├── docs/                   # Lab spec (Markdown), Rope reference
    ├── notes/                  # Implementation notes (overview, complexity analysis)
    ├── initial_template/       # Teacher-provided starter files (reference)
    └── README.md
```

<!-- ## 👤 Author

**Nguyễn Quang Vinh** — HCMUT, Khoa Khoa học và Kỹ thuật Máy tính
GitHub: [@NgqvngVinh](https://github.com/NgqvngVinh) -->
