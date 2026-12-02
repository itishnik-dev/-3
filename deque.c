#include <stdlib.h>

typedef struct deque_node {
    int data;
    struct deque_node *next;
    struct deque_node *prev;
} deque_node;

typedef struct {
    deque_node *head;
    deque_node *tail;
    int size_of_deque;
} deque;

//если 1 - опреация удалась иначе 0
int push_forward(deque *deque_pointer, int data) {
    deque_node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return 0;
    }

    new_node->data = data;
    new_node->next = deque_pointer->head;
    new_node->prev = NULL;

    if (deque_pointer->head == NULL) {
        deque_pointer->tail = new_node;
    } else {
        deque_pointer->head->prev = new_node;
    }
    deque_pointer->head = new_node;

    deque_pointer->size_of_deque += 1;

    return 1;
}

// Returns 1 on success or 0 if allocation fails.
int push_backward(deque *deque_pointer, int data) {
    deque_node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) {
        return 0;
    }

    new_node->data = data;
    new_node->next = NULL;
    new_node->prev = deque_pointer->tail;

    if (deque_pointer->tail == NULL) {
        deque_pointer->head = new_node;
    } else {
        deque_pointer->tail->next = new_node;
    }
    deque_pointer->tail = new_node;

    deque_pointer->size_of_deque += 1;

    return 1;
}


int pop_forward(deque *deque_pointer, int *out_data) {
    deque_node *old_head = deque_pointer->head;
    if (old_head == NULL) {
        return 0;
    }

    *out_data = old_head->data;
    deque_pointer->head = old_head->next;
    if (deque_pointer->head == NULL) {
        deque_pointer->tail = NULL;
    } else {
        deque_pointer->head->prev = NULL;
    }
    free(old_head);

    deque_pointer->size_of_deque -= 1;

    return 1;
}
int pop_backward(deque *deque_pointer, int *out_data) {
    deque_node *old_tail = deque_pointer->tail;
    if (old_tail == NULL) {
        return 0;
    }
    *out_data = old_tail->data;
    deque_pointer->tail = old_tail->prev;

    if (deque_pointer->tail == NULL) {
        deque_pointer->head = NULL;
    } else {
        deque_pointer->tail->next = NULL;
    }
    free(old_tail);

    deque_pointer->size_of_deque -= 1;

    return 1;
}

int return_size_of_deque(deque *deque_pointer) {
    return deque_pointer->size_of_deque;
}