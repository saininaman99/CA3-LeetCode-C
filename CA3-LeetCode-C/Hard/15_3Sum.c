static int compareInts(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

/**
 * Note: The returned array must be malloced; assume caller calls free().
 * Each triplet contains 3 integers. The caller uses returnColumnSizes.
 */
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    int capacity = 16;
    int** result = (int**)malloc(capacity * sizeof(int*));
    *returnSize = 0;
    *returnColumnSizes = NULL;

    qsort(nums, numsSize, sizeof(int), compareInts);

    for (int i = 0; i < numsSize - 2; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long sum = (long)nums[i] + nums[left] + nums[right];

            if (sum < 0) {
                left++;
            } else if (sum > 0) {
                right--;
            } else {
                if (*returnSize == capacity) {
                    capacity *= 2;
                    result = (int**)realloc(result, capacity * sizeof(int*));
                }

                result[*returnSize] = (int*)malloc(3 * sizeof(int));
                result[*returnSize][0] = nums[i];
                result[*returnSize][1] = nums[left];
                result[*returnSize][2] = nums[right];
                (*returnSize)++;

                left++;
                right--;

                while (left < right && nums[left] == nums[left - 1]) left++;
                while (left < right && nums[right] == nums[right + 1]) right--;
            }
        }
    }

    if (*returnSize == 0) {
        free(result);
        result = NULL;
        *returnColumnSizes = NULL;
    } else {
        *returnColumnSizes = (int*)malloc(*returnSize * sizeof(int));
        for (int i = 0; i < *returnSize; i++) {
            (*returnColumnSizes)[i] = 3;
        }
    }

    return result;
}
