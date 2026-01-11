#ifndef DARRAY_UTILITY_H
#define DARRAY_UTILITY_H

#include <stddef.h>
#include "arena_utility.h"

typedef struct
{
    void* data;
    size_t element_size;
    size_t size;
    size_t capacity;
    Arena* allocator;
    size_t type_id;
} DArray;

// Function declarations
DArray DArray_Create(size_t element_size, size_t capacity, Arena* allocator, size_t type_id);
void DArray_Free(DArray* a);
size_t DArray_Size(const DArray* a);
void DArray_Push(DArray* a, const void* data, size_t type_id);
void DArray_Pop(DArray* a, void* out);
const void* DArray_Get(const DArray* a, size_t index);
DArray DArray_Copy(const DArray* src, Arena* allocator);

// Type helper macros
#define TYPE_ID(T) ((size_t)(uintptr_t)(const void*)(#T))
#define DArray_Create_T(T, capacity, allocator) DArray_Create(sizeof(T), (capacity), (allocator), TYPE_ID(T))
#define DArray_Push_T(T, a_ptr, value) do { T temp = (value); DArray_Push((a_ptr), &temp, TYPE_ID(T)); } while (0)
#define DArray_Pop_T(T, a_ptr, out_ptr) DArray_Pop((a_ptr), (void*)(out_ptr))
#define DArray_Get_T(T, a_ptr, index) (*(T*)DArray_Get((a_ptr), (index)))
#define DArray_Set_T(T, a_ptr, index, val) ((*(T*)DArray_Get((a_ptr), (index))) = (val))

#endif
