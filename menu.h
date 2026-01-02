#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <vector>
#include "algorithms.cpp"
using namespace std;

// طباعة طالب واحد
void printStudent(const StudentNode* s) {
    if (!s) {
        cout << "Null student.\n";
        return;
    }
    cout << "Name: " << s->studentName
         << ", ID: " << s->ID
         << ", Age: " << s->StudentAge
         << ", Level: " << s->Level
         << ", GPA: " << s->Gpa
         << endl;
}

// طباعة قائمة طلاب
void printStudents(const vector<StudentNode*>& students) {
    if (students.empty()) {
        cout << "No students to display.\n";
        return;
    }

    cout << "\n--- Students List ---\n";
    for (const auto& s : students) {
        printStudent(s);
    }
    cout << "---------------------\n";
}

// طباعة معلومات الكليات والأقسام
void printUniversityStructure(UniversityNode* uni) {
    if (!uni) {
        cout << "University data is empty.\n";
        return;
    }

    cout << "\n=== University Structure ===\n";
    cout << "University: " << uni->uniName << "\n";
    cout << "Address: " << uni->address << "\n";
    cout << "Founding Year: " << uni->foundingYear << "\n";
    cout << "Total Colleges: " << uni->countCollege << "\n\n";

    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        cout << "College: " << c->collegeName 
             << " (Code: " << c->collegeCode << ")\n";
        cout << "Dean: " << c->deanName << "\n";
        cout << "Departments: " << c->numberOfDepartments << "\n";

        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            cout << "  - Department: " << d->deptName 
                 << " (Code: " << d->deptCode << ")\n";
            cout << "    Students Count: " << d->depcount << "\n";
            
            // طباعة توزيع الطلاب على الباكتس
            Buckets* b = d->bucket;
            while (b != nullptr) {
                int studentCount = 0;
                StudentNode* s = b->sNode;
                while (s != nullptr) {
                    studentCount++;
                    s = s->next;
                }
                cout << "    Bucket " << b->bucketNumber << ": " << studentCount << " students\n";
                b = b->next;
            }
            d = d->next;
        }
        cout << "------------------------\n";
        c = c->next;
    }
}

// دالة لإضافة طالب جديد من خلال الواجهة
void addNewStudentMenu(UniversityNode* uni) {
    if (!uni) {
        cout << "University data is empty.\n";
        return;
    }

    string name, collegeCode, deptCode;
    int age, level, gpa;

    cout << "\n=== Add New Student ===\n";
    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "Enter age: ";
    cin >> age;
    
    cout << "Enter level: ";
    cin >> level;
    
    cout << "Enter GPA: ";
    cin >> gpa;
    
    cout << "Available Colleges:\n";
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        cout << "  Code: " << c->collegeCode << " - " << c->collegeName << "\n";
        c = c->next;
    }
    
    cout << "Enter college code: ";
    cin >> collegeCode;
    
    // عرض الأقسام المتاحة في الكلية المختارة
    c = uni->collegeRoot;
    CollegeNode* selectedCollege = nullptr;
    while (c != nullptr) {
        if (c->collegeCode == collegeCode) {
            selectedCollege = c;
            break;
        }
        c = c->next;
    }
    
    if (!selectedCollege) {
        cout << "Invalid college code!\n";
        return;
    }
    
    cout << "Available Departments in " << selectedCollege->collegeName << ":\n";
    DepartmentNode* d = selectedCollege->deptRoot;
    while (d != nullptr) {
        cout << "  Code: " << d->deptCode << " - " << d->deptName << "\n";
        d = d->next;
    }
    
    cout << "Enter department code: ";
    cin >> deptCode;
    
    // التحقق من صحة كود القسم
    d = selectedCollege->deptRoot;
    bool validDept = false;
    while (d != nullptr) {
        if (d->deptCode == deptCode) {
            validDept = true;
            break;
        }
        d = d->next;
    }
    
    if (!validDept) {
        cout << "Invalid department code!\n";
        return;
    }
    
    // إضافة الطالب للنظام
    StudentNode* newStudent = addStudentToSystem(uni, name, age, collegeCode, deptCode, level, gpa);
    if (newStudent) {
        cout << "Student added successfully!\n";
        printStudent(newStudent);
    }
}

// البحث عن طالب بالكلية والقسم
void searchStudentByCollegeDeptMenu(UniversityNode* uni) {
    if (!uni) {
        cout << "University data is empty.\n";
        return;
    }

    string collegeCode, deptCode;
    
    cout << "\n=== Search Students by College & Department ===\n";
    
    cout << "Available Colleges:\n";
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        cout << "  Code: " << c->collegeCode << " - " << c->collegeName << "\n";
        c = c->next;
    }
    
    cout << "Enter college code: ";
    cin >> collegeCode;
    
    cout << "Enter department code: ";
    cin >> deptCode;
    
    // البحث عن الطلاب في الكلية والقسم المحددين
    vector<StudentNode*> students;
    
    c = uni->collegeRoot;
    while (c != nullptr) {
        if (c->collegeCode == collegeCode) {
            DepartmentNode* d = c->deptRoot;
            while (d != nullptr) {
                if (d->deptCode == deptCode) {
                    // جمع جميع الطلاب من جميع الباكتس في هذا القسم
                    Buckets* b = d->bucket;
                    while (b != nullptr) {
                        StudentNode* s = b->sNode;
                        while (s != nullptr) {
                            students.push_back(s);
                            s = s->next;
                        }
                        b = b->next;
                    }
                    break;
                }
                d = d->next;
            }
            break;
        }
        c = c->next;
    }
    
    if (students.empty()) {
        cout << "No students found in the specified college and department.\n";
    } else {
        cout << "Found " << students.size() << " student(s):\n";
        printStudents(students);
    }
}

// دالة حذف طالب عن طريق ID
void deleteStudentByIDMenu(UniversityNode* uni) {
    if (!uni) {
        cout << "University data is empty.\n";
        return;
    }

    string id;
    
    cout << "\n=== Delete Student by ID ===\n";
    cout << "Enter student ID to delete: ";
    cin >> id;
    
    bool deleted = deleteStudentByID_System(uni, id);
    if (!deleted) {
        cout << "Failed to delete student. Please check the ID.\n";
    }
}

// دالة حذف طالب عن طريق الاسم
void deleteStudentByNameMenu(UniversityNode* uni) {
    if (!uni) {
        cout << "University data is empty.\n";
        return;
    }

    string name;
    int choice;
    
    cout << "\n=== Delete Student by Name ===\n";
    cout << "1. Delete first matching student\n";
    cout << "2. Delete all students with this name\n";
    cout << "Enter choice: ";
    cin >> choice;
    
    cout << "Enter student name to delete: ";
    cin.ignore();
    getline(cin, name);
    
    if (choice == 1) {
        bool deleted = deleteStudentByName_System(uni, name);
        if (!deleted) {
            cout << "Failed to delete student. Please check the name.\n";
        }
    } else if (choice == 2) {
        int count = deleteAllStudentsByName_System(uni, name);
        if (count == 0) {
            cout << "No students found with that name.\n";
        }
    } else {
        cout << "Invalid choice.\n";
    }
}

// واجهة المستخدم الرئيسية
void showMenu(UniversityNode* uni) {
    int choice;

    while (true) {
        cout << "\n========================================\n";
        cout << "     University Management System      \n";
        cout << "========================================\n";
        cout << "1) Search Student by ID (System-wide)\n";
        cout << "2) Search Student by Name (System-wide)\n";
        cout << "3) Search Students by College & Department\n";
        cout << "4) Add New Student\n";
        cout << "5) Show Highest GPA Student\n";
        cout << "6) Show Top 3 Students by GPA\n";
        cout << "7) Show All Students (unsorted)\n";
        cout << "8) Show All Students Sorted by Level\n";
        cout << "9) Show University Structure\n";
        cout << "10) Delete Student by ID\n";
        cout << "11) Delete Student by Name\n";
        cout << "0) Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting...\n";
            break;
        }

        if (!uni) {
            cout << "University data is empty.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                string id;
                cout << "Enter student ID: ";
                cin >> id;
                
                StudentNode* res = searchStudentByID_System(uni, id);
                if (!res) cout << "Student not found.\n";
                else {
                    cout << "Student found:\n";
                    printStudent(res);
                }
                break;
            }
            case 2: {
                string name;
                cout << "Enter student Name: ";
                cin.ignore();
                getline(cin, name);
                StudentNode* res = searchStudentByName_System(uni, name);
                if (!res) cout << "Student not found.\n";
                else {
                    cout << "Student found:\n";
                    printStudent(res);
                }
                break;
            }
            case 3:
                searchStudentByCollegeDeptMenu(uni);
                break;
            case 4:
                addNewStudentMenu(uni);
                break;
            case 5: {
                StudentNode* maxS = findMaxMarks_System(uni);
                if (!maxS) cout << "No students in the system.\n";
                else {
                    cout << "Highest GPA Student:\n";
                    printStudent(maxS);
                }
                break;
            }
            case 6: {
                vector<StudentNode*> top = top3ByMarks_System(uni);
                if (top.empty()) cout << "No students in the system.\n";
                else {
                    cout << "Top 3 Students by GPA:\n";
                    printStudents(top);
                }
                break;
            }
            case 7: {
                vector<StudentNode*> all = getAllStudents_System(uni);
                printStudents(all);
                break;
            }
            case 8: {
                vector<StudentNode*> sorted = sortAllByLevel_System(uni);
                cout << "Students sorted by Level (ascending):\n";
                printStudents(sorted);
                break;
            }
            case 9:
                printUniversityStructure(uni);
                break;
            case 10:
                deleteStudentByIDMenu(uni);
                break;
            case 11:
                deleteStudentByNameMenu(uni);
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }
}

#endif