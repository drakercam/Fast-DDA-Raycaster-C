#include "darray_utility.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

DArray DArray_Create(size_t element_size, size_t capacity, Arena* allocator, size_t type_id)
{
    DArray a;
    a.element_size = element_size;
    a.size = 0;
    a.capacity = (capacity == 0) ? 1 : capacity;
    a.allocator = allocator;
    a.type_id = type_id;

    if (allocator)
        a.data = Arena_Alloc(allocator, a.element_size * a.capacity);
    else
        a.data = malloc(a.element_size * a.capacity);

    if (!a.data)
    {
        fprintf(stderr, "Failed to allocate memory for DArray\n");
        return (DArray){0};
    }

    return a;
}

void DArray_Free(DArray* a)
{
    if (!a) return;
    if (!a->allocator && a->data) free(a->data);
    a->data = NULL;
    a->capacity = 0;
    a->element_size = 0;
    a->size = 0;
    a->type_id = 0;
}

size_t DArray_Size(const DArray* a)
{
    return a ? a->size : 0;
}

void DArray_Push(DArray* a, const void* data, size_t type_id)
{
    if (!a || !data) { fprintf(stderr, "DArray or data is NULL\n"); return; }
    if (a->element_size == 0) { fprintf(stderr, "Invalid element size\n"); return; }
    if (a->type_id != type_id) { fprintf(stderr, "Type mismatch in DArray_Push\n"); return; }

    if (a->size == a->capacity)
    {
        if (a->allocator) { fprintf(stderr, "Arena-backed DArray capacity exceeded\n"); return; }
        a->capacity *= 2;
        void* temp = realloc(a->data, a->element_size * a->capacity);
        if (!temp) { fprintf(stderr, "DArray_Push: realloc failed\n"); return; }
        a->data = temp;
    }

    char* target = (char*)a->data + (a->size * a->element_size);
    memcpy(target, data, a->element_size);
    a->size++;
}

void DArray_Pop(DArray* a, void* out)
{
    if (!a || a->size == 0) { fprintf(stderr, "Cannot pop from empty DArray\n"); return; }
    a->size--;
    if (out)
        memcpy(out, (char*)a->data + a->size * a->element_size, a->element_size);
}

const void* DArray_Get(const DArray* a, size_t index)
{
    if (!a || index >= a->size) { fprintf(stderr, "DArray_Get: index out of bounds\n"); return NULL; }
    return (char*)a->data + (index * a->element_size);
}

DArray DArray_Copy(const DArray* src, Arena* allocator)
{
    if (!src) { fprintf(stderr, "Source DArray is NULL\n"); return (DArray){0}; }
    DArray copy;
    copy.element_size = src->element_size;
    copy.size = src->size;
    copy.capacity = src->capacity;
    copy.allocator = allocator;
    copy.type_id = src->type_id;

    if (allocator)
        copy.data = Arena_Alloc(allocator, copy.capacity * copy.element_size);
    else
        copy.data = malloc(copy.capacity * copy.element_size);

    if (!copy.data) { fprintf(stderr, "Failed to allocate memory for DArray copy\n"); return (DArray){0}; }
    memcpy(copy.data, src->data, src->size * src->element_size);

    return copy;
}