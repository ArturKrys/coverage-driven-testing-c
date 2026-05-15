/*
 * PROPERTY: After inserting any number symbolic keys, the tree must remain
 * balanced and sorted.
 *
 * This test checks that treetable_add() never breaks the BST ordering
 * invariant or the height-balance invariant, even after rebalancing
 * rotations are triggered. We chose 3 symbolic keys to force KLEE
 * to explore rotations via rebalance_after_insert
 */

#include <assert.h>
#include "klee/klee.h"
#include "treetable.h"

/* Ex 2.1 / 2.2. */
extern int balanced(TreeTable *table);
extern int sorted(TreeTable *table);

/* PROPERTY: tree must be balanced and sorted after one insert */
void test_add_single()
{
	int k1;
	klee_make_symbolic(&k1, sizeof(k1), "k1");

	int v1 = 1;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	assert(balanced(table));
	assert(sorted(table));

	treetable_destroy(table);
}

/* PROPERTY: tree must be balanced and sorted after two insert */
void test_add_two()
{
	int k1, k2;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_assume(k1 != k2);

	int v1 = 1, v2 = 2;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	assert(balanced(table));
	assert(sorted(table));

	treetable_add(table, &k2, &v2);
	assert(balanced(table));
	assert(sorted(table));

	treetable_destroy(table);
}

/* PROPERTY: tree must be balanced and sorted after two insert (note: it forces to test rotation branches) */
void test_add_three()
{
	int k1, k2, k3;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_make_symbolic(&k3, sizeof(k3), "k3");
	klee_assume(k1 != k2);
	klee_assume(k1 != k3);
	klee_assume(k2 != k3);

	int v1 = 1, v2 = 2, v3 = 3;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	assert(balanced(table));
	assert(sorted(table));

	treetable_add(table, &k2, &v2);
	assert(balanced(table));
	assert(sorted(table));

	treetable_add(table, &k3, &v3);
	assert(balanced(table));
	assert(sorted(table));

	treetable_destroy(table);
}

/* PROPERTY: overwrite -> inserting a duplicate key updates the value without breaking structure */
void test_add_overwrite()
{
	int k1;
	klee_make_symbolic(&k1, sizeof(k1), "k1");

	int v_old = 1, v_new = 99;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v_old);
	assert(balanced(table));
	assert(sorted(table));

	treetable_add(table, &k1, &v_new);
	assert(balanced(table));
	assert(sorted(table));

	treetable_destroy(table);
}

int main()
{
	test_add_single();
	test_add_two();
	test_add_three();
	test_add_overwrite();
	return 0;
}
