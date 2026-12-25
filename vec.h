#ifndef VEC_H
#define VEC_H

#include <stdio.h>
#include <malloc.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define VEC_DEFAULT_CAPACITY 10

// #define VEC_IMPLEMENTATION
// #define VEC_DEBUG

// errors
#define VEC_ERR_ALLOC -1
#define VEC_ERR_INDEX_OUT_OF_BOUNDS -2
#define VEC_ERR_WRONG_TYPE_SIZE -3
#define VEC_ERR_WRONG_EL_SIZE -4

typedef struct {
    void* _data;
    size_t _el_size;
    size_t _len;
    size_t _cap;
} Vec;

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused"
static void vec__print_err(const char* prefix, int error_code);
#pragma clang diagnostic pop

int vec__err_wrong_type_size(const char* prefix);

Vec* vec_init(size_t el_size);
int vec_init_s(Vec** vec, size_t el_size);
Vec* vec_init_with_cap(size_t el_size, size_t cap);
int vec_init_with_cap_s(Vec** vec, size_t el_size, size_t cap);
Vec* vec_init_with_items(size_t el_size, const void* items,
                          size_t n);
int vec_init_with_items_s(Vec** vec, size_t el_size, const void* items, size_t n);

int vec_reserve(Vec* vec, size_t new_cap);

int vec_push_p(Vec* vec, const void* item);
int vec_push_many(Vec* vec, const void* items, size_t n);
#define vec_push(vec, item)                         \
        sizeof(typeof(item)) == vec->_el_size       \
        ? vec_push_p(vec, (typeof(item)[]){item})   \
        : vec__err_wrong_type_size("vec_push")
int vec_insert_p(Vec* vec, size_t idx, const void* item);
#define vec_insert(vec, idx, item)                          \
        sizeof(typeof(item)) == vec->_el_size               \
        ? vec_insert_p(vec, idx, (typeof(item)[]) {item})   \
        : vec__err_wrong_type_size("vec_insert")


int vec_remove(Vec* vec, size_t idx);
void* vec_pop(Vec* vec);
#define vec_pop_t(vec, type) *(type*)vec_pop(vec)

// use _t functions only if you are sure that the item at the index exists
void* vec_get(const Vec* vec, size_t idx);
#define vec_get_t(vec, idx, type) *(type*)vec_get(vec, idx)
#define vec_front(vec) vec_get(vec, 0)
#define vec_front_t(vec, type) *(type*)vec_front(vec)
#define vec_back(vec) vec_get(vec, vec_len(vec) - 1)
#define vec_back_t(vec, type) *(type*)vec_back(vec)

size_t vec_len(const Vec* vec);
size_t vec_cap(const Vec* vec);
void vec_clear(Vec* vec);

void vec_free(Vec* vec);

#endif

#ifdef VEC_IMPLEMENTATION
#undef VEC_IMPLEMENTATION

static void vec__print_err(const char* prefix, int error_code) {
    #ifdef VEC_DEBUG
    switch(error_code) {
        case 0: break;
        case VEC_ERR_ALLOC:                 fprintf(stderr, "%s: %s\n", prefix, "memory allocation error");
        break;
        case VEC_ERR_INDEX_OUT_OF_BOUNDS:   fprintf(stderr, "%s: %s\n", prefix, "index out of bounds");
        break;
        case VEC_ERR_WRONG_TYPE_SIZE:       fprintf(stderr, "%s: %s\n", prefix, "the size of the provided item doesn't match vec->_el_size");
        break;
        case VEC_ERR_WRONG_EL_SIZE:         fprintf(stderr, "%s: %s\n", prefix, "el_size cannot be zero");
        break;
        default:                            fprintf(stderr, "%s: %s\n", prefix, "[no error message provided]");
        break;
    }
    #else
    (void)prefix;
    (void)error_code;
    #endif // VEC_DEBUG
}

int vec__err_wrong_type_size(const char* prefix) {
    vec__print_err(prefix, VEC_ERR_WRONG_TYPE_SIZE);
    return VEC_ERR_WRONG_TYPE_SIZE;
}

static int vec_realloc(Vec* vec, size_t new_cap) {
    void* data = realloc(vec->_data, new_cap * vec->_el_size);
    if (!data) {
        vec__print_err("vec_init_with_cap_s", VEC_ERR_ALLOC);
        return VEC_ERR_ALLOC;
    }

    vec->_data = data;
    vec->_cap = new_cap;
    return 0;
}

Vec* vec_init(size_t el_size) {
    Vec* vec = NULL;
    vec_init_s(&vec, el_size);
    return vec;
}

int vec_init_s(Vec** vec, size_t el_size) {
    return vec_init_with_cap_s(vec, el_size, VEC_DEFAULT_CAPACITY);
}

Vec* vec_init_with_cap(size_t el_size, size_t cap) {
    Vec* vec = NULL;
    vec_init_with_cap_s(&vec, el_size, cap);
    return vec;
}

int vec_init_with_cap_s(Vec** vec, size_t el_size, size_t cap) {
    if (el_size == 0) {
        vec__print_err("vec_init_with_cap_s", VEC_ERR_WRONG_EL_SIZE);
        return VEC_ERR_WRONG_EL_SIZE;
    }
    void* data = cap != 0 ? malloc(cap * el_size) : NULL;
    if (!data && cap != 0) {
        vec__print_err("vec_init_with_cap_s", VEC_ERR_ALLOC);
        return VEC_ERR_ALLOC;
    }
    Vec* tmp = calloc(1, sizeof(*tmp));
    if (!tmp) {
        free(data);
        vec__print_err("vec_init_with_cap_s", VEC_ERR_ALLOC);
        return VEC_ERR_ALLOC;
    }
    tmp->_el_size = el_size;
    tmp->_cap = cap;
    tmp->_data = data;
    *vec = tmp;
    return 0;
}

Vec* vec_init_with_items(size_t el_size, const void* items, size_t n) {
    Vec* vec = NULL;
    vec_init_with_items_s(&vec, el_size, items, n);
    return vec;
}

int vec_init_with_items_s(Vec** vec, size_t el_size, const void* items,
                              size_t n) {
    int err = vec_init_with_cap_s(vec, el_size, n * 2);
    if (err != 0) {
        return err;
    }
    err = vec_push_many(*vec, items, n);
    return err;
}

int vec_reserve(Vec* vec, size_t new_cap) {
    if (new_cap <= vec->_cap) return 0;
    int ret = vec_realloc(vec, new_cap);
    return ret;
}

int vec_push_p(Vec* vec, const void* item) {
    if (vec->_len == vec->_cap) {
        size_t new_cap = vec->_cap == 0 ? 2 : vec->_cap * 2;
        int ret = vec_realloc(vec, new_cap);
        if (ret != 0) {
            return ret;
        }
    }
    memcpy(vec->_data + vec->_len * vec->_el_size, item, vec->_el_size);
    vec->_len++;
    return 0;
}

int vec_push_many(Vec* vec, const void* items, size_t n) {
    int err = vec_reserve(vec, vec->_len + n);
    for (size_t i = 0; i < n; ++i) {
        if (err != 0) {
            return err;
        }
        err = vec_push_p(vec, items + i * vec->_el_size);
    }
    return 0;
}

int vec_insert_p(Vec* vec, size_t idx, const void* item) {
    if (idx == vec->_len) {
        return vec_push_p(vec, item);
    } else if (idx > vec->_len) {
        vec__print_err("vec_insert_p", VEC_ERR_INDEX_OUT_OF_BOUNDS);
        return VEC_ERR_INDEX_OUT_OF_BOUNDS;
    }

    if (vec->_len == vec->_cap) {
        int ret = vec_realloc(vec, vec->_cap * 2);
        if (ret != 0) {
            return ret;
        }
    }
    // 0 1 n 2 3 4 5
    //     ^
    void* orig = vec->_data + idx * vec->_el_size;
    void* offset = orig + vec->_el_size;
    size_t move_count = vec->_len - idx;
    memmove(offset, orig, move_count * vec->_el_size);
    memcpy(orig, item, vec->_el_size);
    vec->_len += 1;
    return 0;
}

int vec_remove(Vec* vec, size_t idx) {
    if (idx >= vec->_len) {
        vec__print_err("vec_remove", VEC_ERR_INDEX_OUT_OF_BOUNDS);
        return VEC_ERR_INDEX_OUT_OF_BOUNDS;
    } else if (idx == vec->_len - 1) {
        vec_pop(vec);
        return 0;
    }
    // 0 1 2 3 4
    //     ^
    void* orig = vec->_data + idx * vec->_el_size;
    void* offset = orig + vec->_el_size;
    size_t move_count = vec->_len - idx - 1;
    memmove(orig, offset, move_count * vec->_el_size);
    vec->_len--;
    return 0;
}
void* vec_pop(Vec* vec) {
    if (vec->_len == 0) return NULL;
    vec->_len--;
    return vec->_data + vec->_len * vec->_el_size;
}

void* vec_get(const Vec* vec, size_t idx) {
    if (idx < vec->_len) {
        return vec->_data + idx * vec->_el_size;
    } else {
        vec__print_err("vec_get", VEC_ERR_INDEX_OUT_OF_BOUNDS);
        return NULL;
    }
}

void vec_free(Vec* vec) {
    free(vec->_data);
    free(vec);
}

size_t  vec_len(const Vec* vec) { return vec->_len; }
size_t  vec_cap(const Vec* vec) { return vec->_cap; }
void    vec_clear(Vec* vec)     { vec->_len = 0; }

#endif // VEC_IMPLEMENTATION