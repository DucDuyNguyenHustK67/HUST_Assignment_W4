#include <stdio.h>
#include <stdlib.h> // De dung atof()
#include <ctype.h>  // De dung isdigit()

#define MAXOP 100 // Kinh thuoc toi da cua Stack

double stack[MAXOP];
int sp = 0; // Con tro ngan xep (Stack Pointer)

// Ham dua gia tri vao ngan xep 
void push(double f) {
    if (sp < MAXOP)
        stack[sp++] = f;
    else
        printf("Error: Stack full\n");
}

// Ham lay gia tri ra khoi ngan xep
double pop(void) {
    if (sp > 0)
        return stack[--sp];
    else {
        printf("Error: Stack empty\n");
        return 0.0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: expr 2 3 4 + *\n");
        return 1;
    }

    double op2;
    // Duyet qua cac doi so bat dau tu argv[1]
    for (int i = 1; i < argc; i++) {
        char *s = argv[i];

        // Kiem tra neu la toan tu (chi xet ky tu dau tien cua doi so) 
        if (isdigit(s[0]) || (s[0] == '-' && isdigit(s[1]))) {
            push(atof(s));
        } else {
            switch (s[0]) {
                case '+':
                    push(pop() + pop());
                    break;
                case '*':
                    push(pop() * pop());
                    break;
                case '-':
                    op2 = pop();
                    push(pop() - op2);
                    break;
                case '/':
                    op2 = pop();
                    if (op2 != 0.0)
                        push(pop() / op2);
                    else
                        printf("Error: Division by zero\n");
                    break;
                default:
                    printf("Error: Unknown operator %s\n", s);
                    break;
            }
        }
    }

    printf("Result: %.2f\n", pop());
    return 0;
}