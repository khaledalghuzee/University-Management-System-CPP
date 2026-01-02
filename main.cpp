#include <iostream>
#include "menu.h"
using namespace std;

int main() {
    // إنشاء جامعة
    UniversityNode* uni = new UniversityNode("Mareb University", "Mareb", 2016);

    // إضافة كليات (الكود، الاسم، العميد)
    CollegeNode* itcsCollege = uni->addCollege("IT&CS College", "01", "Dr. Maqbool");
    CollegeNode* shariaCollege = uni->addCollege("Sharia & Law College", "02", "Dr. Mohammed");
    CollegeNode* AdministrativeCollege = uni->addCollege("Administrative Scinces College", "03", "Dr. Salim");
    CollegeNode* medicineCollege = uni->addCollege("Medicine College", "04", "Dr. Ahmed");

    // إضافة أقسام لكل كلية (الاسم، الكود)
    itcsCollege->addDepartment("Computer Science", "01");
    itcsCollege->addDepartment("IT Science", "02");
    itcsCollege->addDepartment("Cyber Security", "03");
    
    shariaCollege->addDepartment("Islamic Law", "01");

    AdministrativeCollege->addDepartment("Business Administration", "01");
    AdministrativeCollege->addDepartment("Acounting", "02");
    AdministrativeCollege->addDepartment("Marketing", "03");
    AdministrativeCollege->addDepartment("Expenses & financing", "04");
    AdministrativeCollege->addDepartment("General Administration", "05");
    medicineCollege->addDepartment("General Medicine", "01");

    // إضافة طلاب للنظام
    cout << "Adding students to system...\n";
    
    // طالب في كلية الحاسوب - قسم علوم الحاسوب
    StudentNode* student1 = addStudentToSystem(uni, "Omar", 20, "01", "01", 1, 93);
    StudentNode* student2 = addStudentToSystem(uni, "Ali", 21, "01", "01", 1, 87);
    StudentNode* student17 = addStudentToSystem(uni, "Ali", 21, "01", "01", 1, 87);
    
    // طالب في كلية الحاسوب - قسم الأمن السيبراني
    StudentNode* student3 = addStudentToSystem(uni, "Sara", 22, "01", "03", 2, 99);
    StudentNode* student4 = addStudentToSystem(uni, "Aisha", 23, "01", "03", 2, 85);
    StudentNode* student16 = addStudentToSystem(uni, "Aisha", 23, "01", "03", 2, 85);

    //اضافة طلاب في كلية الشريعة
    StudentNode* student5 = addStudentToSystem(uni, "Hassan", 24, "02", "01", 3, 90);
    StudentNode* student6 = addStudentToSystem(uni, "Fatima", 25, "02", "01", 3, 88);
    //اضافة طلاب في كلية الطب
    StudentNode* student7 = addStudentToSystem(uni, "Yousef", 26, "04", "01", 4, 95);
    StudentNode* student8 = addStudentToSystem(uni, "Laila", 22, "04", "01", 2, 92);    
    //اضافة طلاب في كلية العلوم الادارية
    StudentNode* student9 = addStudentToSystem(uni, "Khaled", 23, "03", "03", 2, 89);
    StudentNode* student10 = addStudentToSystem(uni, "Nadia", 22, "03", "02", 1, 91);
    StudentNode* student11 = addStudentToSystem(uni, "Abdullah", 23, "03", "01", 3, 95);//
    StudentNode* student12 = addStudentToSystem(uni, "Souod", 24, "03", "01", 3, 87);//
    StudentNode* student13 = addStudentToSystem(uni, "Marya", 25, "03", "02", 1, 77);
    StudentNode* student14 = addStudentToSystem(uni, "Juod", 24, "03", "03", 2, 80);
    StudentNode* student15 = addStudentToSystem(uni, "Hamed", 22, "03", "01", 3, 91);//
    StudentNode* student19 = addStudentToSystem(uni, "Salih", 22, "03", "01", 3, 96);//
    

    cout << "\nWelcome to University Management System\n";

    // تشغيل واجهة المستخدم
    showMenu(uni);

    cout << "\nProgram ended.\n";
    return 0;
}





