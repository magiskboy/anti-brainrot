#include <stdio.h>

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; ++i) {
        for (int j = i+1; j < n; ++j) {
            if (arr[i] > arr[j]) {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

int main() {
    int a[10] = {1,4,3,1,3,2,1,0,5,-6};

    printf("Before\n");
    for (int i = 0; i < 10; ++i) {
        printf("%d ", a[i]);
    }

    bubble_sort(a, 10);

    printf("\n");
    printf("After\n");
    for (int i = 0; i < 10; ++i) {
        printf("%d ", a[i]);
    }

    return 0;
}
