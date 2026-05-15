#include "../TreeTable/treetable.h"
#include <assert.h>
#include <stdlib.h>

extern int balanced(TreeTable* t);
extern int sorted(TreeTable* t);

int main() {
    TreeTable *t = NULL;
    treetable_new(&t);

    int keys[] = {50, 25, 75, 10, 30, 60, 90};
    int vals[] = {1, 2, 3, 4, 5, 6, 7};

    for (int i = 0; i < 7; i++) {
        treetable_add(t, &keys[i], &vals[i]);
        // After every modification, the oracles must hold true
        assert(balanced(t) && sorted(t));
    }

    treetable_destroy(t);
    return 0;
}