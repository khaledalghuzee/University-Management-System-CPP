# University Management System (C++)

This is a professional team project to manage university data (Colleges, Departments, and Students). We built this system from scratch using **C++** to learn about memory management and manual data structures.

## 👥 Development Team
This project was a collaborative effort by:
* **Khalid** 
* **Ali** 
* **Abboud** 

## 🏛 System Architecture
The project follows a clear hierarchy:
**University ➔ College ➔ Department ➔ Buckets ➔ Students**

### Why this project is special:
- **Manual Data Structures:** We did not use ready libraries like `std::list`. We built everything using **Pointers** and **Linked Lists** to understand how data is stored in memory.
- **Bucket System (Hashing):** Each department is divided into 4 **Buckets**. The system uses a formula `(ID % 4)` to find the student's bucket. This makes searching for a student much faster.
- **Merge Sort:** We implemented a manual **Merge Sort** algorithm to sort students by GPA or Level. This is a very efficient way to handle sorting ($O(n \log n)$).

## ✨ Main Features
- **Student Management:** Add new students, search by ID or Name, and delete records.
- **University Structure:** View all colleges and departments in a organized way.
- **Academic Reports:** Find the student with the highest GPA and the top 3 students.
- **Memory Control:** Practice using `new` and `delete` to manage the computer's heap memory.

## 📂 Project Files
- `main.cpp`: Starts the system and creates the university data.
- `algorithms.h / .cpp`: Contains the logic for searching, sorting, and student management.
- `menu.h`: Handles the user interface and the interactive menus.

## 🚀 How to Run
1. You need a C++ compiler (like g++).
2. Use the terminal to compile and run:
   ```bash
   g++ main.cpp algorithms.cpp -o university_system
   ./university_system