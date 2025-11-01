#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <limits.h>

typedef struct n_ary_node_t {
    struct n_ary_node_t* first_child_p;
    struct n_ary_node_t* next_sibling_p;
    void* data_p;

} n_ary_node_t;

typedef struct n_ary_tree_t {
    n_ary_node_t* root_node_p;
} n_ary_tree_t;

typedef void (*data_transition_rule_t)(
    void* current_data_p,      // Opaque pointer to the current data
    void*** new_data_array_p,   // Output: Array of pointers to new data
    uint32_t* new_data_count_p // Output: Number of new data items
);

typedef void (*traversion_callback_t)(
    n_ary_node_t* node_p,
    void* data_p,
    void* result_p
);

n_ary_tree_t* n_ary_tree_new_with_depth(uint32_t depth);
n_ary_tree_t* n_ary_tree_new_with_rule(data_transition_rule_t rule,
                                       void* data_p);
void n_ary_tree_dfs(n_ary_tree_t* tree_p,
                    traversion_callback_t traversion_cb,
                    void* data_p,
                    void* result_p);
uint32_t n_ary_tree_get_nodes_count(n_ary_tree_t* tree_p);
void n_ary_tree_print(n_ary_tree_t* tree_p);
