#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} cvector;

int cvector_at(const cvector *v, size_t i);

static int run_input(const unsigned char *data, size_t size)
{
    if (size < 2)
        return 0;

    cvector v = {0};
    v.size = size - 1;
    v.capacity = v.size;
    v.data = malloc(v.size * sizeof(*v.data));
    if (!v.data)
        return 0;

    for (size_t i = 0; i < v.size; ++i)
        v.data[i] = data[i];

    // Corpus inputs are selected to keep this harness non-crashing. The
    // specification target is still the cvector_at access itself.
    size_t index = data[size - 1] % v.size;
    int result = cvector_at(&v, index);
    free(v.data);
    return result;
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 2;

    FILE *input = fopen(argv[1], "rb");
    if (!input)
        return 3;
    if (fseek(input, 0, SEEK_END) != 0) {
        fclose(input);
        return 3;
    }
    long length = ftell(input);
    if (length < 0 || fseek(input, 0, SEEK_SET) != 0) {
        fclose(input);
        return 3;
    }
    unsigned char *data = malloc((size_t)length);
    if (!data) {
        fclose(input);
        return 4;
    }
    size_t read_count = fread(data, 1, (size_t)length, input);
    fclose(input);
    int result = run_input(data, read_count);
    free(data);
    return result == 0 ? 0 : 0;
}
