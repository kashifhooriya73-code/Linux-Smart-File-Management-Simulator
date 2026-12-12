# Linux-Based Duplicate File Detector & Smart File Management Simulator

A C++17 and Linux-based project with a professional web dashboard for scanning files, identifying possible duplicates, organizing file categories, and simulating storage management.

## Project Overview

This project demonstrates basic Linux file management and Operating System concepts through a C++ backend and a Flask-based web interface.

## Features

- **File Scanner:** Scans a selected Linux directory in read-only mode.
- **Duplicate Detector:** Identifies possible duplicates using matching filenames and file sizes.
- **File Categories:** Groups scanned files into categories.
- **Storage Summary:** Demonstrates storage usage using simulated records and a 1 GB capacity.
- **Simulator Records:** Add, search, display, and delete simulated file records.
- **Web Dashboard:** Provides a professional dark-themed interface.

## Technologies Used

| Component | Technology |
|---|---|
| Operating System | Linux / Ubuntu |
| Programming Language | C++17 |
| Compiler | GNU g++ |
| File System | C++ std::filesystem |
| Backend | Flask (Python) |
| Frontend | HTML, CSS, JavaScript |
| Data Persistence | C++ file streams |
| Development Environment | Google Cloud Shell |

## Project Structure

```text
Linux_OS_Project/
├── main.cpp
├── main_backup.cpp
├── gui_backend.cpp
├── gui_backend
├── app.py
├── templates/
│   └── index.html
├── static/
│   └── style.css
├── simulator_records.txt
└── README.md
```

## How to Run

### 1. Compile the C++ backend

```bash
g++ -std=c++17 -Wall -Wextra -pedantic gui_backend.cpp -o gui_backend
```

### 2. Install Flask

```bash
pip install flask
```

### 3. Start the web application

```bash
python3 app.py
```

### 4. Open the dashboard

Use Google Cloud Shell Web Preview and select port 8080.

## Important Notes

- The scanner operates in read-only mode.
- Duplicate detection checks matching filenames and file sizes; it does not compare file contents.
- Deleting a simulator record does not delete the actual Linux file.
- Storage capacity and usage are simulated using stored records, not actual disk usage.

## Group Members

1. Syeda Hooriya Kashif
2. Ayesha Moin
3. Maham Atif
4. Wania Yasin

## Academic Project

**Department:** Computer Science  
**Degree:** BS Software Engineering  
**University:** University of Karachi

---

Developed as an Operating Systems academic project.
