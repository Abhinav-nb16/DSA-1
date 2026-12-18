#include <stdio.h>
#include <stdlib.h>

int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    *returnSize = numsSize - k + 1;
    int* res = (int*)malloc((*returnSize) * sizeof(int));
    int* dq = (int*)malloc(numsSize * sizeof(int));
    int front = 0, rear = -1;
    int idx = 0;
    for (int i = 0; i < numsSize; i++) {
        if (front <= rear && dq[front] <= i - k) {
            front++;
        }
        while (front <= rear && nums[dq[rear]] <= nums[i]) {
            rear--;
        }
        dq[++rear] = i;
        if (i >= k - 1) {
            res[idx++] = nums[dq[front]];
        }
    }
    free(dq);
    return res;
}

int main() {
    int nums[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int k = 3;
    int size;
    int* res = maxSlidingWindow(nums, 8, k, &size);
    for (int i = 0; i < size; i++) {
        printf("%d ", res[i]);
    }
    printf("\n");
    free(res);
    return 0;
}
