# Exam Management System - README

## What is this?

A C++ program that manages students, exam schedules, and grades using a **doubly linked list**.

## Main Features

| Feature | What it does |
|---------|--------------|
| Add/Delete Students | Insert or remove student records |
| Update Grades | Record grades for 5 courses |
| Calculate Final Grade | Converts letter grades (A/B/C/D/F) to average |
| Search | Linear search by name, Binary search by ID |
| Sort | Bubble, Insertion, or Selection sort by ID/Name |
| View Schedule | Shows which exam is on each day |

## Data Structure

```cpp
struct Student {
    string id;           // Student ID
    string name;         // Student name  
    string grades[5];    // Grades for 5 courses
    Student* next;       // Next student in list
    Student* prev;       // Previous student in list
};
```

**Courses:** NA, COA, OOP, CN, ALGORTHM (Monday-Friday)

## How to Use

### Compile & Run
```bash
g++ program.cpp -o exam_system
./exam_system
```

### Menu Options (1-12)
- **1** - Show exam schedule
- **2** - Add a student
- **3** - Update a student's grade
- **4** - Calculate final grade
- **5** - Delete a student
- **6** - Search by name (Linear)
- **7** - Search by ID (Binary - requires sorting first)
- **8** - Sort by ID (Bubble)
- **9** - Sort by name (Insertion)
- **10** - Sort by ID (Selection)
- **11** - Show all students
- **12** - Exit

## Grade Scale

| Grade | Numeric Value |
|-------|---------------|
| A | 90 |
| B | 80 |
| C | 70 |
| D | 60 |
| F | 50 |

Final grade = average of all course grades, converted back to letter grade.

## Important Notes

⚠️ **Data is NOT saved** - All data is lost when program exits  
⚠️ **Must sort by ID first** before using binary search  
⚠️ **Courses are fixed** - cannot be changed at runtime

## Quick Example

```
1. Add Student → ID: S001, Name: John
2. Update Results → Course: OOP, Grade: A  
3. Calculate Grade → Shows final letter grade
4. Display All → Shows John with his grades
```
