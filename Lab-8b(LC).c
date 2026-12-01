#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

int minimumPairRemoval(int* nums, int numsSize) {
    int count = 0;

    while (numsSize > 1) {
        bool isAscending = true;
        int minSum = INT_MAX;
        int ind = -1;

        for (int i = 0; i < numsSize - 1; i++) {
            if (nums[i] > nums[i + 1]) {
                isAscending = false;
            }
            int sum = nums[i] + nums[i + 1];
            if (sum < minSum) {
                minSum = sum;
                ind = i;
            }
        }

        if (isAscending) {
            break;
        }

        count++;
        nums[ind] = minSum;

        for (int i = ind + 1; i < numsSize - 1; i++) {
            nums[i] = nums[i + 1];
        }
        numsSize--;
    }

    return count;
}

int main() {
    int nums1[] = {5, 2, 3, 1};
    int size1 = sizeof(nums1) / sizeof(nums1[0]);
    printf("Output: %d\n", minimumPairRemoval(nums1, size1));

    int nums2[] = {1, 2, 3};
    int size2 = sizeof(nums2) / sizeof(nums2[0]);
    printf("Output: %d\n", minimumPairRemoval(nums2, size2));

    return 0;
}

