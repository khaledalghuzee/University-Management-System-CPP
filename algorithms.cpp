#include "algorithms.h"
#include <iostream>
using namespace std;

//  دالة مساعدة لإضافة طالب جديد
// ===============================
StudentNode* addStudentToSystem(UniversityNode* uni, const string& name, int age, const string& collegeCode, const string& deptCode, int level, int gpa) {
    if (!uni) return nullptr;

    // البحث عن الكلية المناسبة
    CollegeNode* currentCollege = uni->collegeRoot;
    CollegeNode* targetCollege = nullptr;
    
    while (currentCollege != nullptr) {
        if (currentCollege->collegeCode == collegeCode) {
            targetCollege = currentCollege;
            break;
        }
        currentCollege = currentCollege->next;
    }
    
    if (!targetCollege) {
        cout << "College not found!" << endl;
        return nullptr;
    }
    
    // البحث عن القسم المناسب
    DepartmentNode* currentDept = targetCollege->deptRoot;
    DepartmentNode* targetDept = nullptr;
    
    while (currentDept != nullptr) {
        if (currentDept->deptCode == deptCode) {
            targetDept = currentDept;
            break;
        }
        currentDept = currentDept->next;
    }
    
    if (!targetDept) {
        cout << "Department not found!" << endl;
        return nullptr;
    }
    
    // توليد ID للطالب باستخدام العداد الفريد للقسم
    string studentID = targetCollege->generateStudentID(deptCode, targetDept->studentCounter);
    
    // إنشاء الطالب
    StudentNode* newStudent = new StudentNode(name, studentID, age, level, gpa);
    
    // إضافة الطالب إلى الباكت المناسب باستخدام كود الكلية الحقيقي
    targetDept->addStudentToBucket(newStudent, collegeCode);
    
    cout << "Student added successfully! ID: " << studentID << endl;
    return newStudent;
}


//  البحث عن طالب بالـ ID (مُحسّن باستخدام الباكتس)
// ===============================
StudentNode* searchStudentByID_System(UniversityNode* uni, const string& targetID) {
    if (!uni || targetID.length() != 12) return nullptr;

    // استخراج كود القسم من الـ ID (الخانات 5-6)
    string deptCode = targetID.substr(6, 2);
    
    // البحث في جميع الكليات والأقسام
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            if (d->deptCode == deptCode) {
                // استخدام دالة البحث في الباكت المناسب مع كود الكلية الحقيقي
                return d->findStudentInBucket(targetID, c->collegeCode);
            }
            d = d->next;
        }
        c = c->next;
    }
    
    return nullptr;
}


//  البحث عن طالب بالاسم
// ===============================
StudentNode* searchStudentByName_System(UniversityNode* uni, const string& targetName) {
    if (!uni) return nullptr;

    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            Buckets* b = d->bucket;
            while (b != nullptr) {
                StudentNode* s = b->sNode;
                while (s != nullptr) {
                    if (s->studentName == targetName) {
                        return s;
                    }
                    s = s->next;
                }
                b = b->next;
            }
            d = d->next;
        }
        c = c->next;
    }

    return nullptr;
}



//  تجميع جميع الطلاب في الجامعة
// ===============================
vector<StudentNode*> getAllStudents_System(UniversityNode* uni) {
    vector<StudentNode*> all;

    if (!uni) return all;

    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            Buckets* b = d->bucket;
            while (b != nullptr) {
                StudentNode* s = b->sNode;
                while (s != nullptr) {
                    all.push_back(s);
                    s = s->next;
                }
                b = b->next;
            }
            d = d->next;
        }
        c = c->next;
    }

    return all;
}



//  حذف طالب عن طريق الـ ID
// ===============================
bool deleteStudentByID_System(UniversityNode* uni, const string& targetID) {
    if (!uni || targetID.length() != 12) return false;

    // استخراج كود القسم من الـ ID (الخانات 5-6)
    string deptCode = targetID.substr(6, 2);
    
    // البحث في جميع الكليات والأقسام
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            if (d->deptCode == deptCode) {
                // حساب رقم الباكت بناءً على الـ ID
                string yearStr = targetID.substr(8, 4);
                int idNum = stoi(yearStr);
                int bucketNum = idNum % 4;
                
                // البحث في الباكت المناسب
                Buckets* b = d->bucket;
                while (b != nullptr) {
                    if (b->bucketNumber == bucketNum) {
                        StudentNode* current = b->sNode;
                        StudentNode* prev = nullptr;
                        
                        while (current != nullptr) {
                            if (current->ID == targetID) {
                                // الطالب المطلوب حذفه
                                if (prev == nullptr) {
                                    // حذف من بداية القائمة
                                    b->sNode = current->next;
                                } else {
                                    // حذف من منتصف/نهاية القائمة
                                    prev->next = current->next;
                         }
                        
                                delete current;
                                d->depcount--; // تقليل عدد الطلاب في القسم
                                
                           cout << "Student with ID " << targetID << " deleted successfully.\n";
                                return true;
                  }
               prev = current;
                            current = current->next;
                        }
                        break;
                    }
                    b = b->next;
                }
                break;
            }
            d = d->next;
        }
        c = c->next;
    }
    
    cout << "Student with ID " << targetID << " not found.\n";
    return false;
}


//  حذف طالب عن طريق الاسم (يحذف أول تطابق فقط)
// ===============================
bool deleteStudentByName_System(UniversityNode* uni, const string& targetName) {
    if (!uni) return false;

    // البحث في جميع الكليات والأقسام
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            Buckets* b = d->bucket;
            while (b != nullptr) {
                StudentNode* current = b->sNode;
                StudentNode* prev = nullptr;
                
                while (current != nullptr) {
                    if (current->studentName == targetName) {
                        // الطالب المطلوب حذفه
                        if (prev == nullptr) {
                            // حذف من بداية القائمة
                            b->sNode = current->next;
                        } else {
                            // حذف من منتصف/نهاية القائمة
                            prev->next = current->next;
                        }
                        
                        cout << "Student '" << targetName << "' with ID " << current->ID 
                             << " deleted successfully.\n";
                        
                        delete current;
                        d->depcount--; // تقليل عدد الطلاب في القسم
                        return true;
                    }
                    prev = current;
                    current = current->next;
                }
                b = b->next;
            }
            d = d->next;
        }
        c = c->next;
    }
    
    cout << "Student with name '" << targetName << "' not found.\n";
    return false;
}


//  حذف جميع الطلاب بنفس الاسم (نسخة محسنة)
// ===============================
int deleteAllStudentsByName_System(UniversityNode* uni, const string& targetName) {
    if (!uni) return 0;

    int deletedCount = 0;
    
    // البحث في جميع الكليات والأقسام
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            Buckets* b = d->bucket;
            while (b != nullptr) {
                StudentNode* current = b->sNode;
                StudentNode* prev = nullptr;
                
                while (current != nullptr) {
                    if (current->studentName == targetName) {
                        // الطالب المطلوب حذفه
                        StudentNode* toDelete = current;
                        
                        if (prev == nullptr) {
                            // حذف من بداية القائمة
                            b->sNode = current->next;
                            current = b->sNode;
                        } else {
                            // حذف من منتصف/نهاية القائمة
                            prev->next = current->next;
                            current = current->next;
                        }
                        
                        cout << "Deleted student '" << targetName << "' with ID " 
                             << toDelete->ID << endl;
                        
                        delete toDelete;
                        d->depcount--;
                        deletedCount++;
                        
                        // لا نحتاج لتحديث prev لأننا حذفنا العقدة الحالية
                        continue;
                    }
                    prev = current;
                    current = current->next;
                }
                b = b->next;
            }
            d = d->next;
        }
        c = c->next;
    }
    
    if (deletedCount > 0) {
        cout << "Total " << deletedCount << " student(s) with name '" 
             << targetName << "' deleted.\n";
    } else {
        cout << "No students found with name '" << targetName << "'.\n";
    }
    
    return deletedCount;
}

//  Merge Sort حسب Level
// ===============================

// دالة الدمج لـ Level
void mergeByLevel(vector<StudentNode*>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<StudentNode*> leftArr(n1);
    vector<StudentNode*> rightArr(n2);
    
    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (leftArr[i]->Level <= rightArr[j]->Level) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

// الدالة العودية لـ Merge Sort حسب Level
void mergeSortHelperByLevel(vector<StudentNode*>& arr, int left, int right) {
    if (left >= right) return;
    
    int mid = left + (right - left) / 2;
    mergeSortHelperByLevel(arr, left, mid);
    mergeSortHelperByLevel(arr, mid + 1, right);
    mergeByLevel(arr, left, mid, right);
}

// واجهة الاستدعاء لـ Merge Sort حسب Level
void mergeSortByLevel(vector<StudentNode*>& arr) {
    if (arr.size() <= 1) return;
    mergeSortHelperByLevel(arr, 0, arr.size() - 1);
}

//  Merge Sort حسب GPA
// ===============================

// دالة الدمج لـ GPA (تنازلي)
void mergeByGPA(vector<StudentNode*>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<StudentNode*> leftArr(n1);
    vector<StudentNode*> rightArr(n2);
    
    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (leftArr[i]->Gpa >= rightArr[j]->Gpa) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

// الدالة العودية لـ Merge Sort حسب GPA
void mergeSortHelperByGPA(vector<StudentNode*>& arr, int left, int right) {
    if (left >= right) return;
    
    int mid = left + (right - left) / 2;
    mergeSortHelperByGPA(arr, left, mid);
    mergeSortHelperByGPA(arr, mid + 1, right);
    mergeByGPA(arr, left, mid, right);
}

// واجهة الاستدعاء لـ Merge Sort حسب GPA
void mergeSortByGPA(vector<StudentNode*>& arr) {
    if (arr.size() <= 1) return;
    mergeSortHelperByGPA(arr, 0, arr.size() - 1);
}

//  إرجاع قائمة مرتبة حسب Level باستخدام Merge Sort
// ===============================
vector<StudentNode*> sortAllByLevel_System(UniversityNode* uni) {
    vector<StudentNode*> all = getAllStudents_System(uni);
    mergeSortByLevel(all);
    return all;
}

//  أعلى معدل (GPA)
// ===============================
StudentNode* findMaxMarks_System(UniversityNode* uni) {
    if (!uni) return nullptr;

    StudentNode* maxPtr = nullptr;

    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            Buckets* b = d->bucket;
    while (b != nullptr) {
                StudentNode* s = b->sNode;
                while (s != nullptr) {
                    if (maxPtr == nullptr || s->Gpa > maxPtr->Gpa) {
                        maxPtr = s;
                    }
                    s = s->next;
                }
             b = b->next;
                 }
            d = d->next;
        }
        c = c->next;
    }

    return maxPtr;
}

//  أفضل 3 طلاب حسب GPA باستخدام Merge Sort
// ===============================
vector<StudentNode*> top3ByMarks_System(UniversityNode* uni) {
    vector<StudentNode*> all = getAllStudents_System(uni);

    mergeSortByGPA(all);

    vector<StudentNode*> top;
    for (int i = 0; i < 3 && i < all.size(); i++) {
        top.push_back(all[i]);
    }

    return top;
}

//  دوال إضافية للبحث بالكلية والقسم
// ===============================
vector<StudentNode*> getStudentsByCollegeAndDepartment(UniversityNode* uni, const string& collegeCode, const string& deptCode) {
    vector<StudentNode*> students;
    
    if (!uni) return students;

    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        if (c->collegeCode == collegeCode) {
            DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
                if (d->deptCode == deptCode) {
                    Buckets* b = d->bucket;
                while (b != nullptr) {
                        StudentNode* s = b->sNode;
                        while (s != nullptr) {
                     students.push_back(s);
                            s = s->next;
              }
                        b = b->next;
                    }
                    return students;
                }
                d = d->next;
            }
        }
        c = c->next;
    }
    
    return students;
}

//  الحصول على عدد الطلاب في الجامعة
// ===============================
int getTotalStudentsCount(UniversityNode* uni) {
    if (!uni) return 0;

    int count = 0;
    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        DepartmentNode* d = c->deptRoot;
        while (d != nullptr) {
            count += d->depcount;
            d = d->next;
        }
        c = c->next;
    }
    
    return count;
}

//  الحصول على الطلاب في كلية محددة
// ===============================
vector<StudentNode*> getStudentsByCollege(UniversityNode* uni, const string& collegeCode) {
    vector<StudentNode*> students;
    
    if (!uni) return students;

    CollegeNode* c = uni->collegeRoot;
    while (c != nullptr) {
        if (c->collegeCode == collegeCode) {
            DepartmentNode* d = c->deptRoot;
            while (d != nullptr) {
                Buckets* b = d->bucket;
                while (b != nullptr) {
                    StudentNode* s = b->sNode;
                    while (s != nullptr) {
             students.push_back(s);
            s = s->next;
              }
                  b = b->next;
                }
        d = d->next;
            }
          break;
     }
        c = c->next;
    }
    
    return students;
}

//  إرجاع قائمة مرتبة حسب GPA باستخدام Merge Sort
// ===============================
vector<StudentNode*> sortAllByGPA_System(UniversityNode* uni) {
    vector<StudentNode*> all = getAllStudents_System(uni);
    mergeSortByGPA(all);
    return all;
}