#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASHSIZE 101

// Cau truc node trong danh sach lien ket
struct nlist {
    struct nlist *next; // Nut tiep theo trong danh sach
    char *name;         // Tu vung (key)
    int count;          // Tan suat xuat hien (value)
};

// Bang bam: Mang cac con tro den cac node
static struct nlist *hashtab[HASHSIZE];

// Ham bam: Tao chi so tu chuoi dau vao (Tham khao K&R)
unsigned hash(char *s) {
    unsigned hashval;
    for (hashval = 0; *s != '\0'; s++)
        hashval = *s + 31 * hashval;
    return hashval % HASHSIZE;
}

// 1. Ham lookup: Tim kiem hoac tao moi ban ghi
struct nlist *lookup(char *s) {
    struct nlist *np;
    unsigned hashval = hash(s);

    // Duyet danh sach lien ket tai vi tri hashval
    for (np = hashtab[hashval]; np != NULL; np = np->next) {
        if (strcmp(s, np->name) == 0) {
            return np; // Tim thay tu trong bang bam
        }
    }

    // Neu khong tim thay, tao moi ban ghi (nhu yeu cau Problem 6.2)
    np = (struct nlist *) malloc(sizeof(*np));
    if (np == NULL || (np->name = strdup(s)) == NULL) {
        return NULL; // Loi cap phat bo nho
    }

    // Chen node moi vao dau danh sach tai hashtab[hashval]
    np->next = hashtab[hashval];
    hashtab[hashval] = np;
    np->count = 0; // Se duoc tang len o ham main khi xu ly file book.txt

    return np;
}

// 2. Ham cleartable: Giai phong toan bo bo nho da cap phat
void cleartable() {
    struct nlist *np, *temp;

    // Duyet qua tung o trong mang hashtab
    for (int i = 0; i < HASHSIZE; i++) {
        np = hashtab[i];
        while (np != NULL) {
            temp = np->next;    // Luu lai nut tiep theo
            free(np->name);     // Giai phong chuoi name (da strdup)
            free(np);           // Giai phong cau truc node
            np = temp;          // Chuyen den nut tiep theo
        }
        hashtab[i] = NULL; // Xoa con tro sau khi giai phong
    }
}

// Ham phu tro de kiem tra
int main() {
    // Gia su doc tu file book.txt va goi lookup
    struct nlist *p;
    
    p = lookup("HUST");
    if(p) p->count++;
    
    p = lookup("Embedded");
    if(p) p->count++;

    printf("Tu: %s, So lan: %d\n", hashtab[hash("HUST")]->name, hashtab[hash("HUST")]->count);

    // Don dep bo nho truoc khi ket thuc
    cleartable();
    
    return 0;
}