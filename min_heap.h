#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include "rfc_parser.h"

// Min-Heap yapısı
typedef struct {
    Request *array;
    int capacity;
    int size;
} MinHeap;

// Fonksiyon Prototipleri
MinHeap* create_heap(int capacity);
void insert(MinHeap *heap, Request req);
Request extract_min(MinHeap *heap);
void free_heap(MinHeap *heap);
bool is_empty(MinHeap *heap);

#endif