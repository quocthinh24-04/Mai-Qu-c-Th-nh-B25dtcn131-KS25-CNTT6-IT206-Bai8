#include <stdio.h>
#include <stdlib.h>

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in 1 sinh viên (định dạng đơn giản như trong yêu cầu)
void printStudent(Student s) {
    printf("%d %s %d %.1f\n", s.id, s.name, s.age, s.gpa);
}

// Hàm in danh sách sinh viên
void printStudentList(Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
}

/**
 * Sắp xếp danh sách sinh viên theo GPA giảm dần sử dụng Selection Sort
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong danh sách
 * 
 * Giải thích logic thuật toán Selection Sort:
 * 
 * 1. KHÁI NIỆM:
 *    - Selection Sort là thuật toán sắp xếp đơn giản
 *    - Ý tưởng: Tìm phần tử lớn nhất (hoặc nhỏ nhất) và đặt vào vị trí đúng
 *    - Độ phức tạp: O(n²) - không hiệu quả với dữ liệu lớn nhưng dễ hiểu
 * 
 * 2. CÁCH HOẠT ĐỘNG (cho sắp xếp giảm dần):
 *    a) Duyệt từ đầu mảng đến cuối (vòng lặp ngoài: i từ 0 đến n-2)
 *    b) Với mỗi vị trí i, giả sử phần tử tại i là phần tử có GPA lớn nhất (maxIndex = i)
 *    c) Duyệt từ vị trí i+1 đến cuối mảng (vòng lặp trong: j từ i+1 đến n-1)
 *    d) So sánh GPA của students[j] với students[maxIndex]:
 *       - Nếu students[j].gpa > students[maxIndex].gpa
 *       - Thì cập nhật maxIndex = j (tìm được phần tử có GPA lớn hơn)
 *    e) Sau khi duyệt xong, nếu maxIndex != i thì hoán đổi students[i] và students[maxIndex]
 *    f) Kết quả: Sau mỗi lần lặp, phần tử tại vị trí i sẽ là phần tử có GPA lớn nhất trong đoạn [i, n-1]
 * 
 * 3. VÍ DỤ với 3 phần tử [GPA: 7.5, 9.0, 8.0]:
 *    - Lần 1 (i=0): Tìm max trong [0,2] → tìm được 9.0 tại vị trí 1 → đổi chỗ với vị trí 0
 *                   Kết quả: [9.0, 7.5, 8.0]
 *    - Lần 2 (i=1): Tìm max trong [1,2] → tìm được 8.0 tại vị trí 2 → đổi chỗ với vị trí 1
 *                   Kết quả: [9.0, 8.0, 7.5] ✓ Đã sắp xếp xong
 * 
 * 4. SO SÁNH VỚI BUBBLE SORT:
 *    - Bubble Sort: So sánh và đổi chỗ các phần tử liền kề nhiều lần
 *    - Selection Sort: Tìm phần tử lớn nhất rồi mới đổi chỗ một lần
 *    - Selection Sort thường nhanh hơn vì ít lần đổi chỗ hơn
 * 
 * 5. TRƯỜNG HỢP ĐẶC BIỆT:
 *    - Nếu có nhiều sinh viên có cùng GPA: Thuật toán vẫn hoạt động đúng
 *    - Nếu danh sách đã được sắp xếp sẵn: Vẫn phải duyệt hết nhưng không đổi chỗ
 */
void sortByGPADescending(Student students[], int n) {
    // Sử dụng Selection Sort để sắp xếp theo GPA giảm dần
    for (int i = 0; i < n - 1; i++) {
        // Giả sử phần tử tại vị trí i có GPA lớn nhất trong đoạn [i, n-1]
        int maxIndex = i;
        
        // Duyệt từ i+1 đến cuối để tìm phần tử có GPA lớn nhất
        for (int j = i + 1; j < n; j++) {
            // So sánh GPA: nếu lớn hơn thì cập nhật maxIndex
            if (students[j].gpa > students[maxIndex].gpa) {
                maxIndex = j;
            }
        }
        
        // Nếu tìm được phần tử có GPA lớn hơn, hoán đổi
        if (maxIndex != i) {
            Student temp = students[i];
            students[i] = students[maxIndex];
            students[maxIndex] = temp;
        }
    }
}

// Hàm test sắp xếp
void testSort(Student students[], int n, const char* testCase) {
    printf("\n=== Test Case: %s ===\n", testCase);
    
    printf("Danh sach truoc khi sap xep:\n");
    printStudentList(students, n);
    
    // Sắp xếp
    sortByGPADescending(students, n);
    
    printf("\nDanh sach sau khi sap xep:\n");
    printStudentList(students, n);
}

int main() {
    // Test Case 1: GPA bằng nhau
    Student test1[] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 8.0},
        {3, "Chi", 19, 8.0}
    };
    int n1 = 3;
    testSort(test1, n1, "GPA bang nhau");
    
    // Test Case 2: GPA tăng dần sẵn (sau khi sắp xếp sẽ giảm dần)
    Student test2[] = {
        {1, "An", 20, 7.5},
        {2, "Binh", 21, 8.0},
        {3, "Chi", 19, 9.0}
    };
    int n2 = 3;
    testSort(test2, n2, "GPA tang dan san");
    
    // Test Case 3: GPA ngẫu nhiên
    Student test3[] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 7.5},
        {3, "Chi", 19, 9.0},
        {4, "Dung", 22, 6.5},
        {5, "Em", 20, 8.5}
    };
    int n3 = 5;
    testSort(test3, n3, "GPA ngau nhien");
    
    // Test Case 4: Trường hợp có cả GPA bằng nhau và khác nhau
    Student test4[] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 8.0},
        {3, "Chi", 19, 7.5},
        {4, "Dung", 22, 9.0},
        {5, "Em", 20, 8.0}
    };
    int n4 = 5;
    testSort(test4, n4, "GPA co mot so bang nhau");
    
    return 0;
}

