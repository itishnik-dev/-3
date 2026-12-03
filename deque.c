#include <stdlib.h>

#include "deque.h"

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


int get_first_element(deque *deque_pointer, int *out_data) {
    if (deque_pointer->head == NULL) {
        return 0;
    }
    *out_data = deque_pointer->head->data;
    return 1;
}

int get_last_element(deque *deque_pointer, int *out_data) {
    if (deque_pointer->tail == NULL) {
        return 0;
    }
    *out_data = deque_pointer->tail->data;
    return 1;
}

// Восстановление порядка, если push_forward не смог выделить память.
void restore_prefix(deque *deque_pointer, deque *prefix) {
    prefix->tail->next = deque_pointer->head;
    deque_pointer->head->prev = prefix->tail;
    deque_pointer->head = prefix->head;
    deque_pointer->size_of_deque += prefix->size_of_deque;
    *prefix = (deque){0};
}

int get_element_by_index(deque *deque_pointer, int index_of_search, int *out_data) {
    if (deque_pointer == NULL || out_data == NULL ||
        index_of_search < 0 || index_of_search >= return_size_of_deque(deque_pointer)) {
        return 0;
    }

    deque additional_deque = {0};
    int moved = 0;
    for (; moved < index_of_search; moved++) {
        int value;
        if (!get_first_element(deque_pointer, &value) ||
            !push_backward(&additional_deque, value)) {
            break;
        }
        pop_forward(deque_pointer, &value);
    }

    int data;
    int found = moved == index_of_search && get_first_element(deque_pointer, &data);

    // Возвращаем значения с конца временного дека в начало исходного.
    int value;
    while (get_last_element(&additional_deque, &value)) {
        if (!push_forward(deque_pointer, value)) {
            restore_prefix(deque_pointer, &additional_deque);
            return 0;
        }
        pop_backward(&additional_deque, &value);
    }

    if (found) {
        *out_data = data;
    }
    return found;
}
