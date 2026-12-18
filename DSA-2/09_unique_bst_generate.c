#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* createNode(int val, struct TreeNode* left, struct TreeNode* right) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = left;
    node->right = right;
    return node;
}

struct TreeNode** buildTrees(int start, int end, int* returnSize) {
    if (start > end) {
        struct TreeNode** res = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
        res[0] = NULL;
        *returnSize = 1;
        return res;
    }
    int cap = 16;
    int size = 0;
    struct TreeNode** res = (struct TreeNode**)malloc(cap * sizeof(struct TreeNode*));
    for (int i = start; i <= end; i++) {
        int leftSize, rightSize;
        struct TreeNode** leftTrees = buildTrees(start, i - 1, &leftSize);
        struct TreeNode** rightTrees = buildTrees(i + 1, end, &rightSize);
        for (int l = 0; l < leftSize; l++) {
            for (int r = 0; r < rightSize; r++) {
                if (size >= cap) {
                    cap *= 2;
                    res = (struct TreeNode**)realloc(res, cap * sizeof(struct TreeNode*));
                }
                res[size++] = createNode(i, leftTrees[l], rightTrees[r]);
            }
        }
        free(leftTrees);
        free(rightTrees);
    }
    *returnSize = size;
    return res;
}

struct TreeNode** generateTrees(int n, int* returnSize) {
    if (n == 0) {
        *returnSize = 0;
        return NULL;
    }
    return buildTrees(1, n, returnSize);
}

void printPreorder(struct TreeNode* root) {
    if (root == NULL) return;
    printf("%d ", root->val);
    printPreorder(root->left);
    printPreorder(root->right);
}

int main() {
    int count;
    struct TreeNode** trees = generateTrees(3, &count);
    for (int i = 0; i < count; i++) {
        printPreorder(trees[i]);
        printf("\n");
    }
    free(trees);
    return 0;
}
