# EduTrack-C-Student-Management
A C-based student examination system featuring binary file persistence, automated grading logic, and merit-based ranking.

# EduTrack v1.0 | Student Examination Management System

EduTrack is a robust console application developed in **C** to manage academic records. It streamlines departmental workflows by automating result calculations and generating merit lists based on student performance.

## 🚀 Key Features
- Binary Persistence: Records are saved in `.bin` format, ensuring data is retained after the program closes.
- Automated Merit List: Implements a descending sort algorithm to rank students by percentage.
- Input Validation: Mandatory range checks (0-100) for marks to ensure data integrity.
- Multi-Criteria Search: Search records by Roll Number or via partial Name matching.
- Result Engine: Automatically calculates totals, percentages, and assigns letter grades.

## 🛠️ Technical Stack
- Language: C (C11 Standard)
- Data Structures: Structures (struct) and Arrays.
- Storage: Binary File Handling (`fwrite`, `fread`).
- Algorithms: Bubble Sort for performance ranking.

## 📂 Project Structure
- `main.c`: Core source code containing all system logic.
- `student_records.bin`: Local database file (auto-generated).

## 🖥️ Setup and Execution
1. Compile:
   gcc main.c -o edutrack
   ./edutrack
   
