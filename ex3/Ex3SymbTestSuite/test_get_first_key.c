/*
 * PROPERTY: treetable_get_first_key() must return the minimum key currently
 * in the table. After inserting two distinct symbolic keys k1 and k2, the
 * returned first key must be equal to one of them, and less than the other
 *
 * treetable_get_first_key() in 3 different ways:
 *   - tree table empty
 *   - tree table with a single node
 *   - tree table with 2 nodes
 */

#include <assert.h>
#include "klee/klee.h"
#include "treetable.h"

/* PROPERTY: get_first_key on empty table returns error */
void test_empty_table() {
	TreeTable *table;
	int status;
	status = treetable_new(&table);
	assert(status == CC_OK);

	void *first_k = NULL;
	status = treetable_get_first_key(table, &first_k);
	assert(status == CC_ERR_KEY_NOT_FOUND);

	treetable_destroy(table);
}

/* PROPERTY: get_first_key with one element returns that element */
void test_single_node() {
	int k1;
	klee_make_symbolic(&k1, sizeof(k1), "k1");

	TreeTable *table;
	int status;
	status = treetable_new(&table);
	assert(status == CC_OK);

	int v1 = 1;
	treetable_add(table, &k1, &v1);

	void *first_k = NULL;
	status = treetable_get_first_key(table, &first_k);
	assert(status == CC_OK);
	assert(*(int *)first_k == k1);

	treetable_destroy(table);
}

/* PROPERTY: get_first_key with two nodes returns the minimum */
void test_two_nodes() {
	int k1, k2;
	klee_make_symbolic(&k1, sizeof(k1), "k1");
	klee_make_symbolic(&k2, sizeof(k2), "k2");
	klee_assume(k1 != k2);

	TreeTable *table;
	int status;
	status = treetable_new(&table);
	assert(status == CC_OK);

	int v1 = 1, v2 = 2;
	treetable_add(table, &k1, &v1);
	treetable_add(table, &k2, &v2);

	void *first_k = NULL;
	status = treetable_get_first_key(table, &first_k);
	assert(status == CC_OK);
	assert(*(int *)first_k == (k1 < k2 ? k1 : k2));

	treetable_destroy(table);
}

int main() {
	test_empty_table();
	test_single_node();
	test_two_nodes();
	return 0;
}
