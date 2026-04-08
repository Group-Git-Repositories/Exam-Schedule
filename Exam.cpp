
#include <iostream>
#include <string>
using namespace std;

 
struct Student {
    string id;
    string name;
    string grades[5]; 
    Student* next;
    Student* prev;
};


class ExamSystem {
private:
    Student* head;
    string courses[5];
    string days[5] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};

public:
    ExamSystem() {
        head = NULL;
        
        courses[0] = "NA";
        courses[1] = "COA";
        courses[2] = "OOP";
        courses[3] = "CN";
        courses[4] = "ALGORTHM";

    }


    void displaySchedule() {
        cout << "\nExam Schedule:\n";
        for (int i = 0; i < 5; i++) {
            cout << days[i] << ": " << courses[i] << endl;
        }
    }


    void insertStudent(string id, string name) {
        Student* newStudent = new Student;
        newStudent->id = id;
        newStudent->name = name;
        for (int i = 0; i < 5; i++) {
            newStudent->grades[i] = "N/A";
        }
        newStudent->next = NULL;
        newStudent->prev = NULL;

        if (!head) {
            head = newStudent;
        } else {
            Student* temp = head;
            while (temp->next) {
                temp = temp->next;
            }

            temp->next = newStudent;
            newStudent->prev = temp;
        }
        cout << "Student " << name << " added successfully!\n";
    }

    
    void updateResults(string id, string course, string grade) {
        Student* temp = head;
        while (temp && temp->id != id) {
            temp = temp->next;
        }
        if (temp) {
            for (int i = 0; i < 5; i++) {
                if (courses[i] == course) {
                    temp->grades[i] = grade;
                    cout << "Grade updated for " << temp->name << " in " << course << endl;
                    return;
                }
            }
            cout << "Course not found!\n";
        } else {
            cout << "Student not found!\n";
        }
    }




    void calculateGrade(string id) {
        Student* temp = head;
        while (temp && temp->id != id) {
            temp = temp->next;
        }
        if (temp) {
            int total = 0, count = 0;
            for (int i = 0; i < 5; i++) {
                if (temp->grades[i] != "NG") {
                    if (temp->grades[i] == "A") total += 90;
                    else if (temp->grades[i] == "B") total += 80;
                    else if (temp->grades[i] == "C") total += 70;
                    else if (temp->grades[i] == "D") total += 60;
                    else if (temp->grades[i] == "F") total += 50;
                    count++;
                }
            }
            if (count == 0) {
                cout << "No grades available for " << temp->name << endl;
                return;
            }
            int avg = total / count;
            string finalGrade;

            if (avg >= 90) finalGrade = "A";
            else if (avg >= 80) finalGrade = "B";
            else if (avg >= 70) finalGrade = "C";
            else if (avg >= 60) finalGrade = "D";
            else finalGrade = "F";
            cout << "Final grade for " << temp->name << ": " << finalGrade << endl;
        } else {
            cout << "Student not found!\n";
        }
    }

    
    void deleteStudent(string id) {
        Student* temp = head;
        while (temp && temp->id != id) {
            temp = temp->next;
        }
        if (!temp) {
            cout << "Student not found!\n";
            return;
        }
        if (temp == head) {
            head = temp->next;
            if (head) head->prev = NULL;
        } else {
            temp->prev->next = temp->next;
            if (temp->next) temp->next->prev = temp->prev;
        }

        cout << "Student " << temp->name << " deleted successfully!\n";
        delete temp;
    }

    
    void linearSearchByName(string name) {
        Student* temp = head;
        while (temp) {
            if (temp->name == name) {
                displayStudent(temp);
                return;
            }
            temp = temp->next;
        }
        cout << "Student not found!\n";
    }


    void binarySearchByID(string id) {
        
        bubbleSortByID();
        Student* temp = head;
        int size = 0;
        while (temp) {
            size++;
            temp = temp->next;
        }
        Student* arr[size];

        temp = head;
        for (int i = 0; i < size; i++) {
            arr[i] = temp;
            temp = temp->next;
        }
        int left = 0, right = size - 1;
        while (left <= right) {
            int mid = (left + right) / 2;
            if (arr[mid]->id == id) {
                displayStudent(arr[mid]);
                return;
            }
            if (arr[mid]->id < id) left = mid + 1;
            else right = mid - 1;
        }
        cout << "Student not found!\n";
    }


    void bubbleSortByID() {
        if (!head || !head->next) return;
        bool swapped;
        do {
            swapped = false;
            Student* temp = head;
            while (temp->next) {
                if (temp->id > temp->next->id) {
                    swap(temp->id, temp->next->id);
                    swap(temp->name, temp->next->name);

                    for (int i = 0; i < 5; i++) {
                        swap(temp->grades[i], temp->next->grades[i]);
                    }
                    swapped = true;
                }
                temp = temp->next;
            }
        } while (swapped);
        cout << "\nAfter Bubble Sort by ID:\n";
        displayAll();
    }

    void insertionSortByName() {
        if (!head || !head->next);
		return;
        Student* sorted = NULL;
        Student* current = head;
        while (current) {
            Student* next = current->next;
            if (!sorted || sorted->name >= current->name) {
                current->next = sorted;
                if (sorted) sorted->prev = current;
                current->prev = NULL;
                sorted = current;
            } else {
                Student* temp = sorted;
                while (temp->next && temp->next->name < current->name) {
                    temp = temp->next;

                }
                current->next = temp->next;
                if (temp->next) temp->next->prev = current;
                temp->next = current;
                current->prev = temp;
            }
            current = next;
        }
        head = sorted;
        cout << "\nAfter Insertion Sort by Name:\n";
        displayAll();
    }

    void selectionSortByID() {
        Student* temp = head;
        while (temp) {
            Student* min = temp;
            Student* r = temp->next;
            while (r) {
                if (min->id > r->id) min = r;
                r = r->next;
            }
            if (min != temp) {
                swap(temp->id, min->id);
                swap(temp->name, min->name);
                for (int i = 0; i < 5; i++) {
                    swap(temp->grades[i], min->grades[i]);

                }
            }
            temp = temp->next;
        }
        cout << "\nAfter Selection Sort by ID:\n";
        displayAll();
    }


    void displayStudent(Student* student) {
        cout << "\nID: " << student->id << "\nName: " << student->name << "\nGrades:\n";
        for (int i = 0; i < 5; i++) {
            cout << courses[i] << ": " << student->grades[i] << endl;
        }
    }

    
    void displayAll() {
        Student* temp = head;
        while (temp) {
            displayStudent(temp);
            temp = temp->next;
        }
    }
};



int main() {
    ExamSystem system;
    int choice;
    string id, name, course, grade;

    while (true) {
        cout << "\nExam Management System\n";
        cout << "1. Display Exam Schedule\n";
        cout << "2. Add Student\n";
        cout << "3. Update Student Results\n";
        cout << "4. Calculate Student Grade\n";
        cout << "5. Delete Student\n";
        cout << "6. Search Student by Name (Linear)\n";
        cout << "7. Search Student by ID (Binary)\n";
        cout << "8. Sort by ID (Bubble Sort)\n";
        cout << "9. Sort by Name (Insertion Sort)\n";
        cout << "10. Sort by ID (Selection Sort)\n";
        cout << "11. Display All Students\n";
        cout << "12. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                system.displaySchedule();
                break;
            case 2:
                cout << "Enter ID: ";
                getline(cin, id);
                cout << "Enter Name: ";
                getline(cin, name);
                system.insertStudent(id, name);
                break;
            case 3:
                cout << "Enter ID: ";
                getline(cin, id);
                cout << "Enter Course: ";
                getline(cin, course);
                cout << "Enter Grade : ";
                getline(cin, grade);
                system.updateResults(id, course, grade);
                break;
            case 4:
                cout << "Enter ID: ";
                getline(cin, id);
                system.calculateGrade(id);
                break;
            case 5:
                cout << "Enter ID: ";
                getline(cin, id);
                system.deleteStudent(id);

                break;
            case 6:
                cout << "Enter Name: ";
                getline(cin, name);
                system.linearSearchByName(name);
                break;
            case 7:
                cout << "Enter ID: ";
                getline(cin, id);
                system.binarySearchByID(id);
                break;
            case 8:
                system.bubbleSortByID();
                break;
            case 9:
                system.insertionSortByName();
                break;
            case 10:
                system.selectionSortByID();
                break;
            case 11:
                system.displayAll();
                break;
            case 12:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }

    }
}
