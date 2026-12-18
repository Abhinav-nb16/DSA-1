#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int longestValidParentheses(char* s) {
    int n = strlen(s);
    int* stack = (int*)malloc((n + 1) * sizeof(int));
    int top = 0;
    stack[0] = -1;
    int maxLen = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            stack[++top] = i;
        } else {
            top--;
            if (top == -1) {
                stack[++top] = i;
            } else {
                int len = i - stack[top];
                if (len > maxLen) {
                    maxLen = len;
                }
            }
        }
    }
    free(stack);
    return maxLen;
}

int main() {
    char s[] = ")()())";
    printf("%d\n", longestValidParentheses(s));
    return 0;
}
