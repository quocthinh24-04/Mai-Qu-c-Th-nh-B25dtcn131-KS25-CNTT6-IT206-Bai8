#include <stdio.h>
#include <string.h>

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm đọc từ students.txt và lưu vào mảng Student
// Trả về số lượng sinh viên đọc được
int readFromFile(Student students[], int maxSize) {
    FILE *f = fopen("students.txt", "r");
    if (f == NULL) {
        printf("Khong the mo file students.txt de doc!\n");
        return 0;
    }

    char line[200];
    int count = 0;
    
    // Đọc dòng đầu tiên (tiêu đề) và bỏ qua
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return 0;
    }

    // Đọc từng dòng dữ liệu
    while (fgets(line, sizeof(line), f) != NULL && count < maxSize) {
        // Bỏ qua dòng trống
        if (strlen(line) <= 1) continue;
        
        // Parse dòng CSV: ID,Name,Age,GPA
        char name[50];
        int id, age;
        float gpa;
        
        if (sscanf(line, "%d,%49[^,],%d,%f", &id, name, &age, &gpa) == 4) {
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(f);
    return count;
}

// Hàm in danh sách sinh viên
void printStudentList(Student students[], int n) {
    printf("Danh sach doc tu file:\n");
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

int main() {
    Student students[100]; // Mảng để lưu sinh viên đọc từ file
    int n;
    
    // Đọc danh sách từ file
    n = readFromFile(students, 100);
    
    // In danh sách ra màn hình
    if (n > 0) {
        printStudentList(students, n);
    } else {
        printf("Khong co du lieu trong file!\n");
    }
    
    return 0;
}

