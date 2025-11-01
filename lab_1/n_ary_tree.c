#include <assert.h>
#include "n_ary_tree.h"

n_ary_node_t* n_ary_node_new_with_depth(uint32_t depth,
                                        void* data)
{
    n_ary_node_t* result = (n_ary_node_t*)malloc(sizeof(n_ary_node_t));
    result->first_child_p = NULL;
    result->next_sibling_p = NULL;
    result->data_p = data;
    if(depth > 1)
    {
        n_ary_node_t** insertion_p = &(result->first_child_p);
        for(uint32_t i = 0; i < 2; i++)
        {
            n_ary_node_t* new_node_p = n_ary_node_new_with_depth(depth - 1, data);
            *insertion_p = new_node_p;
            insertion_p = &(new_node_p->next_sibling_p);
        }
    }
    return result;
}

n_ary_node_t* n_ary_node_new_with_rule(data_transition_rule_t rule,
                                       void* data_p)
{
    printf("n_ary_node_new_with_rule %p rule, %p data_p\n", rule, data_p);
    n_ary_node_t* result = (n_ary_node_t*)malloc(sizeof(n_ary_node_t));
    result->first_child_p = NULL;
    result->next_sibling_p = NULL;
    result->data_p = data_p;

    void** new_data_array_p = NULL;
    uint32_t new_data_count = 0;

    rule(data_p, &new_data_array_p, &new_data_count);

    n_ary_node_t** insertion_p = &(result->first_child_p);
    for(uint32_t i = 0; i < new_data_count; i++)
    {
        printf("new_node_p\n");
        n_ary_node_t* new_node_p = n_ary_node_new_with_rule(
            rule,
            new_data_array_p[i]);

        *insertion_p = new_node_p;
        insertion_p = &(new_node_p->next_sibling_p);
    }
    printf("n_ary_node_new_with_rule end\n");

    return result;
}

void n_ary_node_print(n_ary_node_t* node_p, uint8_t depth_level)
{
    printf("%*cnode:\n", depth_level * 4, ' ');
    if(node_p == NULL)
    {
        printf("%*cNULL\n", depth_level * 4, ' ');
        return;
    }
    printf("%*caddress: %p\n", depth_level * 4, ' ', node_p);
    printf("%*cdata pointer: %p", depth_level * 4, ' ', node_p->data_p);
    printf("\n");
    printf("%*cfirst child: %p\n", depth_level * 4, ' ', node_p->first_child_p);
    printf("%*cnext sibling: %p\n", depth_level * 4, ' ', node_p->next_sibling_p);

    printf("%*cnode end\n", depth_level * 4, ' ');

    if(node_p->first_child_p != NULL)
    {
        n_ary_node_print(node_p->first_child_p, depth_level + 1);
    }

    if(node_p->next_sibling_p != NULL)
    {
        n_ary_node_print(node_p->next_sibling_p, depth_level);
    }
}
static void n_ary_node_dfs(n_ary_node_t* node_p,
                           traversion_callback_t traversion_cb,
                           void* data_p,
                           void* result_p)
{
    if(NULL == node_p || NULL == traversion_cb)
    {
        return;
    }

    traversion_cb(node_p, data_p, result_p);
    n_ary_node_dfs(node_p->first_child_p, traversion_cb, data_p, result_p);
    n_ary_node_dfs(node_p->next_sibling_p, traversion_cb, data_p, result_p);
}

uint32_t n_ary_node_get_nodes_count(n_ary_node_t* node_p)
{
    const uint32_t self = 1;
    uint32_t children_count = 0;
    if(NULL != node_p->first_child_p)
    {
        children_count = n_ary_node_get_nodes_count(node_p->first_child_p);
    }
    uint32_t siblings_count = 0;
    if(NULL != node_p->next_sibling_p)
    {
        siblings_count = n_ary_node_get_nodes_count(node_p->next_sibling_p);
    }
    return self + children_count + siblings_count;
}


n_ary_tree_t* n_ary_tree_new_with_depth(uint32_t depth)
{
    void* data = NULL;
    n_ary_tree_t* result = (n_ary_tree_t*)malloc(sizeof(n_ary_tree_t));
    result->root_node_p = n_ary_node_new_with_depth(depth, data);
    return result;
}

n_ary_tree_t* n_ary_tree_new_with_rule(data_transition_rule_t rule,
                                       void* data_p)
{
    n_ary_tree_t* result = (n_ary_tree_t*)malloc(sizeof(n_ary_tree_t));
    result->root_node_p = n_ary_node_new_with_rule(rule, data_p);
    return result;
}

void n_ary_tree_print(n_ary_tree_t* tree_p)
{
    n_ary_node_t* current_node_p = tree_p->root_node_p;
    n_ary_node_print(current_node_p, 1);
}

void n_ary_tree_dfs(n_ary_tree_t* tree_p,
                    traversion_callback_t traversion_cb,
                    void* data_p,
                    void* result_p)
{
    n_ary_node_dfs(tree_p->root_node_p, traversion_cb, data_p, result_p);
}

uint32_t n_ary_tree_get_nodes_count(n_ary_tree_t* tree_p)
{
    return n_ary_node_get_nodes_count(tree_p->root_node_p);
}
