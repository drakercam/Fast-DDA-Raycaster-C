#ifndef ARENA_UTILITY_H
#define ARENA_UTILITY_H

#include <stddef.h>
#include <stdint.h>

typedef struct
{
    void* start;
    void* current;
    void* end;
} Arena;

void Arena_Reset(Arena* a);
void* Arena_Alloc(Arena* a, size_t size);
void Arena_Free(Arena* a);
Arena Arena_Create(size_t capacity);

#endif
