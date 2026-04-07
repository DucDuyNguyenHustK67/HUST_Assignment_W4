#include <stdio.h>

/**
 * @brief Kiem tra xem chuoi t co xuat hien o cuoi chuoi s hay khong
 * @param s Chuoi nguon 
 * @param t Chuoi can kiem tra
 * @return 1 neu khop, 0 neu khong khop
 */
int strend(char *s, char *t) {
    char *s_start = s;
    char *t_start = t;

    // 1. Di chuyen con tro s den cuoi chuoi s
    while (*s) {
        s++;
    }

    // 2. Di chuyen con tro t den cuoi chuoi t
    while (*t) {
        t++;
    }

    // 3. So sanh nguoc tu cuoi ve dau
    // Dieu kien: t van con ky tu de so sanh va s chua lui qua dau chuoi 
    while (t >= t_start) {
        if (*s != *t) {
            return 0; // Khong khop
        }
        if (s == s_start && t > t_start) {
            return 0; // t dai hon s
        }
        s--;
        t--;
    }

    return 1; // Khop hoan toan
}

int main() {
    char str1[] = "Hanoi University of Science and Technology";
    char str2[] = "Technology";
    char str3[] = "Science";

    printf("Kiem tra '%s' trong '%s': %d\n", str2, str1, strend(str1, str2));
    printf("Kiem tra '%s' trong '%s': %d\n", str3, str1, strend(str1, str3));

    return 0;
}