#include "treetable.h"
#include <assert.h>
#include <stdio.h>

/* From test000001.ktest: {'k': 0, 'k1': 0, 'k2': 16777217} */
/* From test000002.ktest: {'k': 0, 'k1': 16777216, 'k2': 0} */
/* From test000003.ktest: {'k': 0, 'k1': 0, 'k2': 16777217} */
/* From test000004.ktest: {'k': 0, 'k1': 16777216, 'k2': 0} */


/* PROPERTY: get on completely empty table -> error  */
void test_get_empty(int k)
{
	void *val_got = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	status = treetable_get(table, &k, &val_got);
	assert(status == CC_ERR_KEY_NOT_FOUND);

	treetable_destroy(table);
}


/* PROPERTY: insert k1, get k1 -> should return his value  */
/* get k2 (never inserted and k2 != k1) -> error */
void test_get_after_insert(int k1, int k2)
{
	int val1 = 1;
	void *val_got = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	status = treetable_add(table, &k1, &val1);
	assert(status == CC_OK);
	status = treetable_get(table, &k1, &val_got);
	assert(status == CC_OK);
	assert(val_got == &val1);

	status = treetable_get(table, &k2, &val_got);
	assert(status == CC_ERR_KEY_NOT_FOUND);

	treetable_destroy(table);
}


/* PROPERTY 3: insert k1 twice (overwrite) and then get k1 -> returns the new value */
void test_get_after_overwrite(int k1)
{
	int val_old = 1, val_new = 99;
	void *val_got = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	status = treetable_add(table, &k1, &val_old);
	assert(status == CC_OK);
	status = treetable_get(table, &k1, &val_got);
	assert(status == CC_OK);
	assert(val_got == &val_old);

	status = treetable_add(table, &k1, &val_new);
	assert(status == CC_OK);
	status = treetable_get(table, &k1, &val_got);
	assert(status == CC_OK);
	assert(val_got == &val_new);

	treetable_destroy(table);
}


/* PROPERTY: two distinct keys -> each returns it's own value */
void test_get_two_keys(int k1, int k2)
{
	int val1 = 1, val2 = 2;
	void *val_got = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	status = treetable_add(table, &k1, &val1);
	assert(status == CC_OK);
	status = treetable_add(table, &k2, &val2);
	assert(status == CC_OK);

	status = treetable_get(table, &k1, &val_got);
	assert(status == CC_OK);
	assert(val_got == &val1);

	status = treetable_get(table, &k2, &val_got);
	assert(status == CC_OK);
	assert(val_got == &val2);

	treetable_destroy(table);
}

void run_all(int k, int k1, int k2) {
    test_get_empty(k);
	test_get_after_insert(k1, k2);
	test_get_after_overwrite(k1);
	test_get_two_keys(k1, k2);
}

int main(void) {
    printf("Concrete test suite from KLEE output for TreeTable.\n");

    run_all(0, 0, 16777217);
    run_all(0, 16777216, 0);
    run_all(0, 0, 16777217);
    run_all(0, 16777216, 0);

    return 0;
}
