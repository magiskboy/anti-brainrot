#include <stdio.h>
#include <stdlib.h>

struct node_t {
    struct node_t* next;
    int value;
};

int main() {
    int a[10] = {1,4,3,1,3,2,1,0,5,-6};
    
    struct node_t* ll = malloc(sizeof(struct node_t));
    ll->value = a[0];

    struct node_t* prev = ll;
    for (int i = 0; i < 10; ++i) {
        struct node_t* node = malloc(sizeof(struct node_t));
        node->value = a[i];
        prev->next = node;
        prev = node;
    }

    struct node_t* current = ll;
    printf("Before\n");
    while (current) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");

    return 0;
}
