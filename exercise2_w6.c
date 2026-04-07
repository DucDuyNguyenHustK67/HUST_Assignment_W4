#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Dinh nghia cac tuy chon cho moi truong 
typedef struct {
    int numeric;   // -n
    int reverse;   // -r
    int fold;      // -f (khong phan biet hoa thuong)
} SortOptions;

/**
 * @brief Ham trich xuat con tro den truong thu n trong mot dong
 */
char *get_field(char *line, int field_index) {
    char *p = line;
    int count = 1;
    while (count < field_index && *p != '\0') {
        if (*p == ' ' || *p == '\t') count++;
        p++;
    }
    return p;
}

/**
 * @brief Ham so sanh tuy chinh chi tung truong 
 */
int compare_fields(const void *a, const void *b, SortOptions *opt, int field_idx) {
    char *s1 = get_field(*(char **)a, field_idx);
    char *s2 = get_field(*(char **)b, field_idx);

    if (opt->numeric) {
        double v1 = atof(s1);
        double v2 = atof(s2);
        if (v1 < v2) return opt->reverse ? 1 : -1;
        if (v1 > v2) return opt->reverse ? -1 : 1;
        return 0;
    }

    int res = opt->fold ? strcasecmp(s1, s2) : strcmp(s1, s2);
    return opt->reverse ? -res : res;
}