#include <stdio.h>
#include <stdlib.h>
#include "min_heap.h"

// Heap oluşturma (Memory Allocation)
MinHeap* create_heap(int capacity) {
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    if (heap == NULL) return NULL;

    heap->capacity = capacity;
    heap->size = 0;
    heap->array = (Request *)malloc(capacity * sizeof(Request));
    
    if (heap->array == NULL) {
        free(heap);
        return NULL;
    }
    return heap;
}

// İki düğümü takas etme (Swap)
void swap(Request *a, Request *b) {
    Request temp = *a;
    *a = *b;
    *b = temp;
}

// Aşağıdan yukarıya dengeleme (Insert için)
void heapify_up(MinHeap *heap, int index) {
    int parent = (index - 1) / 2;
    // Eğer çocuğun urgency değeri, ebeveynden küçükse (daha öncelikliyse) yer değiştir
    if (index > 0 && heap->array[index].urgency < heap->array[parent].urgency) {
        swap(&heap->array[index], &heap->array[parent]);
        heapify_up(heap, parent);
    }
}

// Yukarıdan aşağıya dengeleme (Extract için)
void heapify_down(MinHeap *heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    // Sol çocuğu kontrol et
    if (left < heap->size && heap->array[left].urgency < heap->array[smallest].urgency) {
        smallest = left;
    }

    // Sağ çocuğu kontrol et
    if (right < heap->size && heap->array[right].urgency < heap->array[smallest].urgency) {
        smallest = right;
    }

    // Eğer en küçük eleman ebeveyn değilse, takas et ve aşağı inmeye devam et
    if (smallest != index) {
        swap(&heap->array[index], &heap->array[smallest]);
        heapify_down(heap, smallest);
    }
}

// Kuyruğa yeni istek ekleme
void insert(MinHeap *heap, Request req) {
    // Kapasite dolduysa Realloc ile 2 katına çıkar (Dinamik Bellek Yönetimi)
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->array = (Request *)realloc(heap->array, heap->capacity * sizeof(Request));
        if (heap->array == NULL) {
            printf("Bellek genisletme hatasi!\n");
            exit(1);
        }
    }

    // Elemanı dizinin sonuna ekle
    heap->array[heap->size] = req;
    int current_index = heap->size;
    heap->size++;

    // Ağacı dengele
    heapify_up(heap, current_index);
}

// En öncelikli isteği kuyruktan çıkarma
Request extract_min(MinHeap *heap) {
    if (heap->size <= 0) {
        Request empty_req = {-1, -1, false, ""}; // Hata durumu
        return empty_req;
    }

    if (heap->size == 1) {
        heap->size--;
        return heap->array[0];
    }

    // En üstteki (kök) elemanı al
    Request root = heap->array[0];

    // En sondaki elemanı köke taşı ve boyutu azalt
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;

    // Ağacı yeniden dengele
    heapify_down(heap, 0);

    return root;
}

bool is_empty(MinHeap *heap) {
    return heap->size == 0;
}

// Belleği sisteme iade etme (Memory Leak önleme)
void free_heap(MinHeap *heap) {
    if (heap != NULL) {
        free(heap->array);
        free(heap);
    }
}