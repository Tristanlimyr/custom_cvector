#include <stddef.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} cvector;

int cvector_at(const cvector *v, size_t i)
{
    return v->data[i];
}
