# Lab Management System (LMS)

A console-based Lab Management System built in C++ as a semester project.

**Authors:** 23L-0978 & 23L-0536

## 📋 Features

- **Venue Management** — Buildings and rooms with capacity tracking
- **User Roles** — Instructor, Teaching Assistant (TA), Attendant, HOD, Academic Officer
- **Lab Scheduling** — Schedule management, timesheets, and make-up labs
- **Course Management** — Course and section handling
- **Colorized Console UI** — Windows console with color-coded output for better readability
- **File I/O** — Data persistence via file streams

## 🏗️ Project Structure

```
LMS_SOURCE-CODE.cpp    # Full C++ source code (3783 lines)
Documentation.pdf      # Project documentation
design_diagrams.pdf    # UML and design diagrams
cccc.html              # Code complexity analysis report
```

## 🚀 How to Run

### Requirements
- Windows OS (uses Windows console API for colors)
- C++ compiler (g++ / MinGW or MSVC)

### Compile & Run
```bash
g++ LMS_SOURCE-CODE.cpp -o LMS.exe
./LMS.exe
```

Or open in Visual Studio and build the project.

## 🏛️ Object-Oriented Design

Key classes:
- `Venue` → `Building`, `Room` (inheritance)
- `Person` → `Instructor`, `TA`, `Attendant`, `HOD`, `AcademicOfficer` (inheritance)
- `Timing` → `Schedule`, `Timesheet`, `MakeUpLab` (inheritance)
- `Lab`, `Course`, `Section`, `LabSystem`

## 📄 Documentation

See `Documentation.pdf` for full system documentation and `design_diagrams.pdf` for UML diagrams.
