#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>
#include <vector>
using namespace std;

//  تعريف هياكل النظام
// ===============================
struct StudentNode
{
    string studentName;
    StudentNode *next;
    int StudentAge;
    string ID; // سيكون بتنسيق: YYYYCCDDSSSS
    int Level;
    int Gpa;

    StudentNode(string name, const string &id, int age, int level, int gpa)
    {
        studentName = name;
        ID = id;
        StudentAge = age;
        Level = level;
        next = nullptr;
        Gpa = gpa;
    }
};


//  تقسيم كل قسم الى باكتس بحيث يسهل عملية البحث والادارة
// ---------------------------------------------------------
struct Buckets
{
    StudentNode *sNode; // رأس قائمة الطلاب في هذا الباكت
    Buckets *next;      // الباكت التالي
    int bucketNumber;   // رقم الباكت (0-3)

    Buckets(int num)
    {
        next = nullptr;
        sNode = nullptr;
        bucketNumber = num;
    }
};


//  هيكل القسم (Department Node)
// -----------------------------
struct DepartmentNode
{
    string deptName;
    string deptCode; // كود القسم (مثلاً "02")
    long depcount;
    string HeadDep;       // رئيس القسم
    DepartmentNode *next; // القسم التالي في نفس الكلية
    Buckets *bucket;      // رأس قائمة الحزم(Buckets)
    int studentCounter;   // عداد فريد لكل قسم

    DepartmentNode(string name, string code)
    {
        deptName = name;
        deptCode = code;
        next = nullptr;
        bucket = nullptr;
        depcount = 0;
        studentCounter = 1095;  // بداية من 1095

        // إنشاء 4 buckets لكل قسم
        for (int i = 0; i < 4; i++)
        {
            Buckets *newBucket = new Buckets(i);
            newBucket->next = bucket;
            bucket = newBucket;
        }
    }

    // دالة لإضافة طالب إلى الباكت المناسب
    void addStudentToBucket(StudentNode *student, const string& collegeCode)
    {
        if (!student)
            return;

        // حساب رقم الباكت: (سنة + قسم + كلية) % 4
        string yearStr = student->ID.substr(8, 4);
        int id= stoi(yearStr);

        int bucketNum = id % 4;

        // البحث عن الباكت المناسب
        Buckets *currentBucket = bucket;
        while (currentBucket != nullptr)
        {
            if (currentBucket->bucketNumber == bucketNum)
            {
                // إضافة الطالب في بداية قائمة الباكت
                student->next = currentBucket->sNode;
                currentBucket->sNode = student;
                depcount++;// زيادة عداد الطلاب في القسم
                break;
            }
            currentBucket = currentBucket->next;
        }
    }

    // دالة للبحث عن طالب في الباكت المناسب بناءً على ID
    StudentNode *findStudentInBucket(const string &targetID, const string& collegeCode)
    {
        string yearStr = targetID.substr(8, 4);
        int id= stoi(yearStr);

        int bucketNum = id % 4;

        Buckets *currentBucket = bucket;
        while (currentBucket != nullptr)
        {
            if (currentBucket->bucketNumber == bucketNum)
            {
                StudentNode *currentStudent = currentBucket->sNode;
                while (currentStudent != nullptr)
                {
                    if (currentStudent->ID == targetID)
                    {
                        return currentStudent;
                    }
                    currentStudent = currentStudent->next;
                }
                break;
            }
            currentBucket = currentBucket->next;
        }
        return nullptr;
    }
};


//  هيكل الكلية (College Node)
// -------------------------------
struct CollegeNode
{
    string collegeName;
    string collegeCode;      // كود الكلية (سيستخدم في توليد ID)
    string deanName;         // اسم العميد
    int numberOfDepartments; // عدد الأقسام
    int totalColleges;       // إجمالي عدد الكليات

    DepartmentNode *deptRoot; // رأس قائمة الأقسام
    CollegeNode *next;        // الكلية التالية

    CollegeNode(string name, string code, string dean, int totalCollegesCount)
    {
        collegeName = name;
        collegeCode = code;
        deanName = dean;
        numberOfDepartments = 0;
        totalColleges = totalCollegesCount;
        deptRoot = nullptr;
        next = nullptr;
    }

    // إضافة قسم للكلية
    void addDepartment(string name, string code)
    {
        DepartmentNode *newDept = new DepartmentNode(name, code);
        newDept->next = deptRoot;
        deptRoot = newDept;
        numberOfDepartments++;
    }

    // توليد ID فريد للطالب
    string generateStudentID(const string &deptCode, int& studentCounter)
    {
        string year = "2025";
        
        // تنسيق جديد: YYYY + CC + DD + SSSS
        string collegeNumStr = collegeCode;  // خانتان
        string deptNumStr = deptCode;        // خانتان
    
        string studentNumStr = to_string(studentCounter);
        while (studentNumStr.length() < 4)
        {
            studentNumStr = "0" + studentNumStr;
        }
        
        studentCounter++;
        return year + collegeNumStr + deptNumStr + studentNumStr;
    }
};


//. هيكل الجامعة (University Node)
// ---------------------------------------------------------
struct UniversityNode
{
    string uniName;
    string address;
    int foundingYear;
    int countCollege;
    int totalColleges; // إجمالي عدد الكليات

    CollegeNode *collegeRoot; // رأس قائمة الكليات
    UniversityNode *next;     // جامعة تالية

    UniversityNode(string name, string addr, int year)
    {
        uniName = name;
        address = addr;
        countCollege = 0;
        totalColleges = 0;
        foundingYear = year;
        collegeRoot = nullptr;
        next = nullptr;
    }

    // إضافة كلية للجامعة
    CollegeNode *addCollege(string name, string code, string dean)
    {
        CollegeNode *newCollege = new CollegeNode(name, code, dean, ++totalColleges);
        newCollege->next = collegeRoot;
        collegeRoot = newCollege;
        countCollege++;
        return newCollege;
    }
};


//  دوال الحذف
// ===============================
bool deleteStudentByID_System(UniversityNode* uni, const string& targetID);
bool deleteStudentByName_System(UniversityNode* uni, const string& targetName);

// البحث في النظام كامل (جامعة واحدة)
StudentNode *searchStudentByID_System(UniversityNode *uni, const string &targetID);
StudentNode *searchStudentByName_System(UniversityNode *uni, const string &targetName);

// تجميع الطلاب على مستوى الجامعة
std::vector<StudentNode *> getAllStudents_System(UniversityNode *uni);

// الفرز حسب Level باستخدام Merge Sort
void mergeSortByLevel(std::vector<StudentNode *> &arr);
std::vector<StudentNode *> sortAllByLevel_System(UniversityNode *uni);

// الفرز حسب GPA باستخدام Merge Sort
void mergeSortByGPA(std::vector<StudentNode *> &arr);
std::vector<StudentNode *> sortAllByGPA_System(UniversityNode *uni);

// التقارير
StudentNode *findMaxMarks_System(UniversityNode *uni);
std::vector<StudentNode *> top3ByMarks_System(UniversityNode *uni);

// دوال مساعدة جديدة
StudentNode *addStudentToSystem(UniversityNode *uni, const string &name, int age,const string &collegeCode, const string &deptCode,int level, int gpa);

// دوال البحث والإحصائيات الإضافية
vector<StudentNode *> getStudentsByCollegeAndDepartment(UniversityNode *uni,const string &collegeCode,const string &deptCode);
vector<StudentNode *> getStudentsByCollege(UniversityNode *uni, const string &collegeCode);
int getTotalStudentsCount(UniversityNode *uni);

#endif 