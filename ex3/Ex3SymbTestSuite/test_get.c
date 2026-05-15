/*
 * PROPERTY: A key-value pair that was just inserted must be retrievable via
 * treetable_get(), and the returned value must be pointer-identical to what
 * was passed to treetable_add(). Looking up a key that was never inserted
 * must return CC_ERR_KEY_NOT_FOUND.
 */

#include <assert.h>
#include "klee/klee.h"
#include "treetable.h"

/* PROPERTY: get on completely empty table -> error  */
void test_get_empty()
{
	int k;
	klee_make_symbolic(&k, sizeof(k), "k");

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
/*           get k2 (never inserted and k2 != k1) -> error */
void test_get_after_insert()
{
	int k1, k2;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_assume(k1 != k2);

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
void test_get_after_overwrite()
{
	int k1;
	klee_make_symbolic(&k1, sizeof(k1), "k1");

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
void test_get_two_keys()
{
	int k1, k2;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_assume(k1 != k2);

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

int main()
{
	test_get_empty();
	test_get_after_insert();
	test_get_after_overwrite();
	test_get_two_keys();
	return 0;
}
