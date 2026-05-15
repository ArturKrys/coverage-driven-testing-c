/*
 * PROPERTY: If treetable_get_greater_than(k) returns CC_OK,
 * the returned key must be strictly greater than k. If k has no successor
 * in the table (it is the maximum, or is not present), the function must
 * return CC_ERR_KEY_NOT_FOUND.
 */

#include <assert.h>
#include "klee/klee.h"
#include "treetable.h"

/* PROPERTY: single node -> the only element has no successor */
void test_get_greater_than_single_node()
{
	int k1;
	klee_make_symbolic(&k1, sizeof(k1), "k1");

	int v1 = 1;
	void *succ = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	status = treetable_get_greater_than(table, &k1, &succ);
	assert(status == CC_ERR_KEY_NOT_FOUND);

	treetable_destroy(table);
}

/* PROPERTY: two nodes                                           */
/*   - get_greater_than the smaller key -> returns the other key */
/*   - get_greater_than the larger key  -> error                 */
void test_get_greater_than_two_nodes()
{
	int k1, k2;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_assume(k1 != k2);

	int v1 = 1, v2 = 2;
	void *succ = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	treetable_add(table, &k2, &v2);

	int min_k = (k1 < k2) ? k1 : k2;
	int max_k = (k1 < k2) ? k2 : k1;
	void *min_ptr = (k1 < k2) ? (void *)&k1 : (void *)&k2;
	void *max_ptr = (k1 < k2) ? (void *)&k2 : (void *)&k1;

	int rc_min = treetable_get_greater_than(table, min_ptr, &succ);
	assert(rc_min == CC_OK);
	assert(*(int *)succ > min_k);

	status = treetable_get_greater_than(table, max_ptr, &succ);
	assert(status == CC_ERR_KEY_NOT_FOUND);

	treetable_destroy(table);
}

/* PROPERTY: three distinct nodes                                       */
/*   - get_greater_than the smaller key -> should return the middle key */
void test_get_greater_than_three_nodes(void)
{
	int k1, k2, k3;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_make_symbolic(&k3, sizeof(k3), "k3");

	klee_assume(k1 < k2 && k2 < k3);

	int v1 = 1, v2 = 2, v3 = 3;
	void *succ = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	treetable_add(table, &k2, &v2);
	treetable_add(table, &k3, &v3);

	status = treetable_get_greater_than(table, &k1, &succ);
	assert(status == CC_OK);
	assert(*(int *)succ == k2);

	treetable_destroy(table);
}

/* PROPERTY: key never inserted -> error */
void test_get_greater_than_absent_key()
{
	int k1, k2, k3, k_absent;
	klee_make_symbolic(&k1,       sizeof(k1),       "k1");
	klee_make_symbolic(&k2,       sizeof(k2),       "k2");
	klee_make_symbolic(&k3,       sizeof(k3),       "k3");
	klee_make_symbolic(&k_absent, sizeof(k_absent), "k_absent");

	klee_assume(k1 != k2);
	klee_assume(k1 != k3);
	klee_assume(k2 != k3);
	klee_assume(k_absent != k1);
	klee_assume(k_absent != k2);
	klee_assume(k_absent != k3);

	int v1 = 1, v2 = 2, v3 = 3;
	void *succ = NULL;
	int status;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	treetable_add(table, &k2, &v2);
	treetable_add(table, &k3, &v3);

	status = treetable_get_greater_than(table, &k_absent, &succ);
	assert(status == CC_ERR_KEY_NOT_FOUND);

	treetable_destroy(table);
}

int main()
{
	test_get_greater_than_single_node();
	test_get_greater_than_two_nodes();
	test_get_greater_than_three_nodes();
	test_get_greater_than_absent_key();
	return 0;
}
