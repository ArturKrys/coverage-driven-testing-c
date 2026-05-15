#include "../TreeTable/treetable.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main() {
    TreeTable *t = NULL;
    treetable_new(&t);

    int k1 = 10, v1 = 100;
    int k2 = 20, v2 = 200;
    treetable_add(t, &k1, &v1);
    treetable_add(t, &k2, &v2);

    void *out_val = NULL;
    
    // Test treetable_get
    treetable_get(t, &k1, &out_val);
    assert(*(int*)out_val == 100);

    // Test treetable_get_first_key
    void *out_key = NULL;
    treetable_get_first_key(t, &out_key);
    assert(*(int*)out_key == 10);

    // Test treetable_get_greater_than
    treetable_get_greater_than(t, &k1, &out_key);
    assert(*(int*)out_key == 20);

    treetable_destroy(t);
    return 0;
}