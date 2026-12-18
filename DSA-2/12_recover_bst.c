#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* first;
struct TreeNode* second;
struct TreeNode* prevNode;

struct TreeNode* createNode(int val) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void inorder(struct TreeNode* root) {
    if (root == NULL) return;
    inorder(root->left);
    if (prevNode != NULL && prevNode->val > root->val) {
        if (first == NULL) {
            first = prevNode;
        }
        second = root;
    }
    prevNode = root;
    inorder(root->right);
}

void recoverTree(struct TreeNode* root) {
    first = NULL;
    second = NULL;
    prevNode = NULL;
    inorder(root);
    if (first != NULL && second != NULL) {
        int temp = first->val;
        first->val = second->val;
        second->val = temp;
    }
}

void printInorder(struct TreeNode* root) {
    if (root == NULL) return;
    printInorder(root->left);
    printf("%d ", root->val);
    printInorder(root->right);
}

int main() {
    struct TreeNode* root = createNode(1);
    root->left = createNode(3);
    root->left->right = createNode(2);

    recoverTree(root);
    printInorder(root);
    printf("\n");
    return 0;
}
