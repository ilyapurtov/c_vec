#include <assert.h>

#define VEC_IMPLEMENTATION
#include "vec.h"

void test_init() {
    Vec* vec;
    int ret = vec_init_s(&vec, sizeof(unsigned char));
    assert(ret == 0);
    assert(vec->_cap == VEC_DEFAULT_CAPACITY);
    assert(vec->_data);
    assert(vec->_el_size == sizeof(unsigned char));
    assert(vec->_len == 0);
    vec_free(vec);

    ret = vec_init_with_cap_s(&vec, sizeof(int), 15);
    assert(ret == 0);
    assert(vec->_cap == 15);
    assert(vec->_data);
    assert(vec->_el_size == sizeof(int));
    assert(vec->_len == 0);
    vec_free(vec);

    ret = vec_init_with_items_s(&vec, sizeof(int), (int[]){1, 2, 3}, 3);
    assert(ret == 0);
    assert(vec->_cap == 6);
    assert(vec->_data);
    assert(vec->_el_size == sizeof(int));
    assert(vec->_len == 3);
    assert(vec_get_t(vec, 0, int) == 1);
    assert(vec_get_t(vec, 1, int) == 2);
    assert(vec_get_t(vec, 2, int) == 3);
    vec_free(vec);

    // capacity 0
    ret = vec_init_with_cap_s(&vec, sizeof(int), 0);
    assert(ret == 0);
    assert(vec->_cap == 0);
    assert(vec->_data == NULL);
    assert(vec->_el_size == sizeof(int));
    assert(vec->_len == 0);

    vec_push(vec, 5);
    assert(vec->_cap == 2);
    assert(vec->_data);
    assert(vec->_el_size == sizeof(int));
    assert(vec->_len == 1);
    assert(vec_get_t(vec, 0, int) == 5);
    vec_free(vec);

    // el_size 0
    vec = NULL;
    ret = vec_init_with_cap_s(&vec, 0, 10);
    assert(ret == VEC_ERR_WRONG_EL_SIZE);
    assert(vec == NULL);
}

void test_push_insert() {
    size_t cap = 3;
    Vec* vec = vec_init_with_cap(sizeof(int), cap);

    vec_insert(vec, 0, 10); // should call push
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec_cap(vec) == cap);

    // invalid index
    int ret = vec_insert(vec, 10, 5);
    assert(ret == VEC_ERR_INDEX_OUT_OF_BOUNDS);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec->_len == 1);
    assert(vec->_cap == cap);

    // invalid type size (insert)
    ret = vec_insert(vec, 0, 15.l);
    assert(ret == VEC_ERR_WRONG_TYPE_SIZE);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec->_len == 1);
    assert(vec->_cap == cap);

    // invalid type size (push)
    ret = vec_push(vec, 15.l);
    assert(ret == VEC_ERR_WRONG_TYPE_SIZE);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec->_len == 1);
    assert(vec->_cap == cap);

    vec_push(vec, 20);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec_get_t(vec, 1, int) == 20);
    assert(vec_cap(vec) == cap);

    vec_insert(vec, 1, 15);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec_get_t(vec, 1, int) == 15);
    assert(vec_get_t(vec, 2, int) == 20);
    assert(vec_cap(vec) == cap);

    vec_insert(vec, 0, 5);
    assert(vec_get_t(vec, 0, int) == 5);
    assert(vec_get_t(vec, 1, int) == 10);
    assert(vec_get_t(vec, 2, int) == 15);
    assert(vec_get_t(vec, 3, int) == 20);
    assert(vec_cap(vec) == cap * 2);

    vec_free(vec);
    vec = vec_init_with_cap(sizeof(int), 2);
    vec_push_many(vec, (int[]){1, 2, 3}, 3);
    assert(vec_get_t(vec, 0, int) == 1);
    assert(vec_get_t(vec, 1, int) == 2);
    assert(vec_get_t(vec, 2, int) == 3);
    assert(vec->_cap == 3);

    free(vec);
}

void test_push_insert_p() {
    Vec* vec = vec_init(sizeof(int));
    {
        int test = 10;
        vec_push_p(vec, &test);
    }
    assert(vec_get_t(vec, 0, int) == 10);
    free(vec);
}

void test_get() {
    Vec* vec = vec_init(sizeof(int));
    assert(vec_get(vec, 0) == NULL);
    assert(vec_front(vec) == NULL);
    assert(vec_back(vec) == NULL);

    vec_push(vec, 10);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec_front(vec) == vec_back(vec));
    assert(vec_front_t(vec, int) == 10);
    assert(vec_back_t(vec, int) == 10);

    vec_push(vec, 20);
    assert(vec_get_t(vec, 0, int) == 10);
    assert(vec_get_t(vec, 1, int) == 20);
    assert(vec_front_t(vec, int) == 10);
    assert(vec_back_t(vec, int) == 20);

    free(vec);
}

void test_remove() {
    Vec* vec = vec_init(sizeof(int));
    int ret = vec_remove(vec, 0);
    assert(ret == VEC_ERR_INDEX_OUT_OF_BOUNDS);
    assert(vec->_len == 0);

    vec_push(vec, 10);
    vec_remove(vec, 0); // should call vec_pop
    assert(vec->_len == 0);

    vec_push_many(vec, (int[]){1, 2, 3}, 3);
    vec_remove(vec, 1);
    assert(vec->_len == 2);
    assert(vec_get_t(vec, 0, int) == 1);
    assert(vec_get_t(vec, 1, int) == 3);

    vec_pop(vec);
    assert(vec->_len == 1);
    assert(vec_get_t(vec, 0, int) == 1);
}

int main() {
    test_init();
    test_push_insert();
    test_push_insert_p();
    test_get();
    test_remove();
    return 0;
}