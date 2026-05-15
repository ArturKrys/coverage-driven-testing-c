/* * Property: Red-Black Tree Invariant Preservation (Balanced & Sorted).
 * Description: Replays a specific sequence of additions that triggers 
 * an invariant violation found by AFL++.
 */

#include "../TreeTable/treetable.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

// Logic oracles from Exercise 2.1 and 2.2
extern int balanced(TreeTable* t);
extern int sorted(TreeTable* t);

int main() {
    TreeTable *t = NULL;
    if (treetable_new(&t) != CC_OK) return 1;

    // Operation 1: add(key: 0x010200e7, val: 0x02000102)
    int k1 = 0x010200e7; int v1 = 0x02000102;
    treetable_add(t, &k1, &v1);
    assert(balanced(t) && sorted(t));

    // Operation 2: add(key: 0x00000000, val: 0x22010000)
    int k2 = 0x00000000; int v2 = 0x22010000;
    treetable_add(t, &k2, &v2);
    assert(balanced(t) && sorted(t));

    // Operation 3: add(key: 0x00010102, val: 0x000a0ab4) 
    // (Decoded from bytes 12-1A: Op 0x00, Key 00010102, Val 000a0ab4)
    int k3 = 0x00010102; int v3 = 0x000a0ab4;
    treetable_add(t, &k3, &v3);
    
    // The fuzzer reported a crash on line 35 of your harness (the assertion).
    // We explicitly check it here.
    if (!(balanced(t) && sorted(t))) {
        fprintf(stderr, "Invariant Violated!\n");
        treetable_destroy(t);
        return 1; // Expected failure path for a crash test
    }

    treetable_destroy(t);
    return 0;
}

/* * ASAN / ASSERTION REPORT:
 * ---------------------------------------------------
 * harness_test: Ex2Harness/harness.c:35: int main(): 
 * Assertion `balanced(t) && sorted(t)' failed.
 * ---------------------------------------------------
 */