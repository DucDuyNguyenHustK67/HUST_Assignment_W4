#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* next;
};

// Ham hien thi tat ca cac phan tu trong danh sach
void display(struct node* head) {
    struct node* p;
    printf("List: ");
    for (p = head; p != NULL; p = p->next) {
        printf("%d -> ", p->data);
    }
    printf("NULL\n");
}

// Ham them mot phan tu vao cuoi danh sach va tra ve con tro toi dau danh sach moi
struct node* addback(struct node* head, int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) return head; // Kiểm tra lỗi cấp phát[cite: 1]
    
    new_node->data = data;
    new_node->next = NULL;

    if (head == NULL) return new_node;

    struct node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
    return head;
}

// Ham tim kiem phan tu
struct node* find(struct node* head, int data) {
    struct node* p;
    for (p = head; p != NULL; p = p->next) {
        if (p->data == data) return p;
    }
    return NULL;
}

// Xoa mot nut cu the tu ham tim kiem, truong hop xoa nut dau
struct node* delnode(struct node* head, struct node* pelement) {
    if (head == NULL || pelement == NULL) return head;

    // Trường hợp pelement là nút đầu[cite: 1]
    if (head == pelement) {
        struct node* next_node = head->next;
        free(head);
        return next_node;
    }

    // Tìm nút đứng trước pelement
    struct node* prev;
    for (prev = head; prev != NULL && prev->next != pelement; prev = prev->next)
        ;

    if (prev != NULL && prev->next == pelement) {
        prev->next = pelement->next;
        free(pelement);
    }
    return head;
}

// Giai phong toan bo bo nho cua danh sach
void freelist(struct node* head) {
    struct node* p, *q;
    for (p = head; p != NULL; p = q) {
        q = p->next; 
        free(p);
    }
}

// Ma kiem thu cac truong hop
int main() {
    struct node* head = NULL;

    // Test addback
    head = addback(head, 10);
    head = addback(head, 20);
    head = addback(head, 30);
    display(head);

    // Test find
    struct node* target = find(head, 20);
    if (target) printf("Found node with data: %d\n", target->data);

    // Test delnode
    printf("Deleting 20...\n");
    head = delnode(head, target);
    display(head);

    // Test xoa nut dau tien
    printf("Deleting head (10)...\n");
    head = delnode(head, find(head, 10));
    display(head);

    // Test giai phong bo nho
    freelist(head);
    head = NULL;

    return 0;
}


