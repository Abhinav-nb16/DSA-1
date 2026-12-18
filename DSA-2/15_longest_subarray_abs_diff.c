#include <stdio.h>
#include <stdlib.h>

int longestSubarray(int* nums, int numsSize, int limit) {
    int* maxDq = (int*)malloc(numsSize * sizeof(int));
    int* minDq = (int*)malloc(numsSize * sizeof(int));
    int maxF = 0, maxR = -1;
    int minF = 0, minR = -1;
    int left = 0, maxLen = 0;
    for (int right = 0; right < numsSize; right++) {
        while (maxF <= maxR && nums[maxDq[maxR]] <= nums[right]) {
            maxR--;
        }
        maxDq[++maxR] = right;
        while (minF <= minR && nums[minDq[minR]] >= nums[right]) {
            minR--;
        }
        minDq[++minR] = right;
        while (nums[maxDq[maxF]] - nums[minDq[minF]] > limit) {
            left++;
            if (maxDq[maxF] < left) maxF++;
            if (minDq[minF] < left) minF++;
        }
        int len = right - left + 1;
        if (len > maxLen) {
            maxLen = len;
        }
    }
    free(maxDq);
    free(minDq);
    return maxLen;
}

int main() {
    int nums[] = {10, 1, 2, 4, 7, 2};
    int limit = 5;
    printf("%d\n", longestSubarray(nums, 6, limit));
    return 0;
}
