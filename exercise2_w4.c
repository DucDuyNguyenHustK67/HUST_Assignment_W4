#include <stdio.h>
#include <stdlib.h>

// Dinh nghia cau truc node theo yeu cau
struct tnode {
    int data;
    struct tnode* left;
    struct tnode* right;
};

// Ham talloc: Cap phat mot node moi voi du lieu cho truoc 
struct tnode* talloc(int data) {
    struct tnode* p = (struct tnode*)malloc(sizeof(struct tnode));
    if (p != NULL) {
        p->data = data;
        p->left = p->right = NULL;
    }
    return p;
}

// Ham addnode: Them mot gia tri vao cay nhi phan tim kiem
struct tnode* addnode(struct tnode* p, int data) {
    if (p == NULL) {
        p = talloc(data);
    } else if (data < p->data) {
        p->left = addnode(p->left, data);
    } else if (data > p->data) {
        p->right = addnode(p->right, data);
    }
    return p;
}

// Ham preorder: Duyet cay theo thu tu truoc (Root -> Left -> Right) 
void preorder(struct tnode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Ham inorder: Duyet cay theo thu tu giua (Left -> Root -> Right) 
void inorder(struct tnode* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

// Ham deltree: Xoa toan bo cay va tra ve so luong node da xoa (post-order: Left -> Right -> Root) 
int deltree(struct tnode* root) {
    if (root == NULL) {
        return 0;
    }
    
    int count = deltree(root->left);
    count += deltree(root->right);
    
    free(root);
    return count + 1;
}

// Ma kiem thu cac truong hop
int main() {
    struct tnode* root = NULL;
    
    // Chen cac phan tu theo thu tu: 3, 1, 0, 2, 8, 6, 5, 9 
    int elements[] = {3, 1, 0, 2, 8, 6, 5, 9};
    int n = sizeof(elements) / sizeof(elements[0]);
    
    printf("--- Bat dau chen cac phan tu ---\n");
    for (int i = 0; i < n; i++) {
        root = addnode(root, elements[i]);
    }
    
    // Hien thi ket qua duyet Pre-order
    printf("\n(c) Pre-order traversal: ");
    preorder(root);
    printf("\n");
    
    // Hien thi ket qua duyet In-order
    printf("(d) In-order traversal (sorted): ");
    inorder(root);
    printf("\n");
    
    // Xoa cay va in so luong node da giai phong
    printf("\n(e) Dang xoa cay...");
    int deletedNodes = deltree(root);
    printf("\nSo luong node da xoa: %d\n", deletedNodes);
    
    return 0;
}


