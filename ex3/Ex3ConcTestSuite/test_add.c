#include "treetable.h"
#include <assert.h>
#include <stdio.h>

/* From test000001.ktest: {'k1': 0, 'k2': 16777216, 'k3': 0} */
/* From test000002.ktest: {'k1': 0, 'k2': -2147483648, 'k3': 0} */
/* From test000003.ktest: {'k1': 0, 'k2': -2147483648, 'k3': 0} */
/* From test000004.ktest: {'k1': 0, 'k2': 16777216, 'k3': 0} */
/* From test000005.ktest: {'k1': 0, 'k2': -2130706432, 'k3': 0} */
/* From test000006.ktest: {'k1': 0, 'k2': 16777216, 'k3': 0} */
/* From test000007.ktest: {'k1': 0, 'k2': 16777216, 'k3': 0} */
/* From test000008.ktest: {'k1': 0, 'k2': -2130706432, 'k3': 0} */
/* From test000009.ktest: {'k1': 0, 'k2': 16777216, 'k3': 0} */
/* From test000010.ktest: {'k1': 0, 'k2': 16777216, 'k3': 0} */
/* From test000011.ktest: {'k1': 0, 'k2': -2130706432, 'k3': 0} */
/* From test000012.ktest: {'k1': 0, 'k2': -2130706432, 'k3': 0} */

/* Ex 2.1 / 2.2. */
extern int balanced(TreeTable *table);
extern int sorted(TreeTable *table);

/* PROPERTY: tree must be balanced and sorted after one insert */
void test_add_single(int k1)
{
	int v1 = 1;
	int status;
	int is_balanced;
	int is_sorted;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_destroy(table);
}

/* PROPERTY: tree must be balanced and sorted after two insert */
void test_add_two(int k1, int k2)
{
	int v1 = 1, v2 = 2;
	int status;
	int is_balanced;
	int is_sorted;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_add(table, &k2, &v2);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_destroy(table);
}

/* PROPERTY: tree must be balanced and sorted after two insert (note: it forces to test rotation branches) */
void test_add_three(int k1, int k2, int k3)
{
	int v1 = 1, v2 = 2, v3 = 3;
	int status;
	int is_balanced;
	int is_sorted;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v1);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_add(table, &k2, &v2);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_add(table, &k3, &v3);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_destroy(table);
}

/* PROPERTY: overwrite -> inserting a duplicate key updates the value without breaking structure */
void test_add_overwrite(int k1)
{
	int v_old = 1, v_new = 99;
	int status;
	int is_balanced;
	int is_sorted;

	TreeTable *table;
	status = treetable_new(&table);
	assert(status == CC_OK);

	treetable_add(table, &k1, &v_old);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_add(table, &k1, &v_new);
	is_balanced = balanced(table);
	assert(is_balanced);
	is_sorted = sorted(table);
	assert(is_sorted);

	treetable_destroy(table);
}

void run_all(int k1, int k2, int k3) {
	test_add_single(k1);
	test_add_two(k1, k2);
	test_add_three(k1, k2, k3);
	test_add_overwrite(k1);
}

int main() {
    printf("Concrete test suite from KLEE output for TreeTable.\n");

    run_all(0, 16777216, 0);
    run_all(0, -2147483648, 0);
    run_all(0, -2147483648, 0);
    run_all(0, 16777216, 0);
    run_all(0, -2130706432, 0);
    run_all(0, 16777216, 0);
    run_all(0, 16777216, 0);
    run_all(0, -2130706432, 0);
    run_all(0, 16777216, 0);
    run_all(0, 16777216, 0);
    run_all(0, -2130706432, 0);
    run_all(0, -2130706432, 0);

    return 0;
}
