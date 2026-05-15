#include "treetable.h"
#include <assert.h>
#include <stdio.h>

/* From test000001.ktest: {} // TRIGGERED ERROR: PTR FAIL */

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
void test_single_node(int k1) {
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
void test_two_nodes(int k1, int k2) {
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

void run_all(int k1, int k2) {
	test_empty_table();
	test_single_node(k1);
	test_two_nodes(k1, k2);
}

int main() {
    printf("Concrete test suite from KLEE output for TreeTable.\n");

    run_all(0, 1);

    return 0;
}
