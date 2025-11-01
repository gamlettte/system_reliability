#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <assert.h>
#include "system_graph.h"
#include "n_ary_tree.h"

static void do_data_transition_rule(
    system_graph_t* system_graph_p,
    void*** new_data_array_pp,
    uint32_t* new_data_count_p)
{
    uint32_t vertex_list_count = system_graph_p->vertex_list_count;
    bool** adjacency_matrix = system_graph_p->adjacency_matrix;
    uint32_t new_states_count = 0;

    for(int i = 1; i < vertex_list_count - 1; i++) // for first and last graph nodes
    {
        bool is_working = false;
        for(int ii = 0; ii < vertex_list_count; ii++)
        {
            if(true == adjacency_matrix[i][ii])
            {
                is_working = true;
            }
        }
        if(is_working)
        {
            new_states_count++;
        }
    }
    *new_data_count_p = new_states_count;

    *new_data_array_pp = (void**)malloc(sizeof(void*) * new_states_count);
    void** insertion_array_p = *new_data_array_pp;
    uint32_t insertion_index = 0;
    for(int i = 1; i < vertex_list_count - 1; i++) // for first and last graph nodes
    {
        bool is_working = false;
        for(int ii = 0; ii < vertex_list_count; ii++)
        {
            if(true == adjacency_matrix[i][ii])
            {
                is_working = true;
            }
        }
        if(is_working)
        {
            system_graph_t* new_system_graph_p = NULL;
            system_graph_deep_copy(system_graph_p, &new_system_graph_p);
            memset(new_system_graph_p->adjacency_matrix[i], 0, sizeof(bool) * vertex_list_count); 
            insertion_array_p[insertion_index] = (void*)new_system_graph_p;
            insertion_index++;
        }
    }
}

void data_transition_rule(
    void* current_data_p,
    void*** new_data_array_p,
    uint32_t* new_data_count_p)
{
    if(NULL == current_data_p)
    {
        printf("NULL == current_data_p\n");
        new_data_array_p = NULL;
        new_data_count_p = NULL;
        return;
    }

    if(NULL == new_data_array_p)
    {
        printf("NULL == new_data_array_p\n");
        new_data_count_p = NULL;
        return;
    }

    if(NULL == new_data_count_p)
    {
        printf("NULL == new_data_count_p\n");
        new_data_array_p = NULL;
        return;
    }

    system_graph_t* system_graph_p = (system_graph_t*)current_data_p;
    if(false == system_graph_status_check(system_graph_p))
    {
        new_data_array_p = NULL;
        new_data_count_p = NULL;
        return;
    }

    do_data_transition_rule(system_graph_p, new_data_array_p, new_data_count_p);
}

void print_tree_data(n_ary_node_t* node_p, void* data_p, void* result_p)
{
    system_graph_t* graph_p = (system_graph_t*)node_p->data_p;
    if(NULL == graph_p)
    {
        return;
    }
    system_graph_print(graph_p);
}


typedef struct diff_eq_system_t {
    double** coefficients_grid;
} diff_eq_system_t;

diff_eq_system_t* diff_eq_system_new(uint32_t states_count)
{
    double** coefficients_grid = (double**)malloc(sizeof(double*) * states_count);
    for(uint32_t i = 0; i < states_count; i++)
    {
        coefficients_grid[i] = (double*)malloc(sizeof(double) * states_count);
        for(uint32_t ii = 0; ii < states_count; ii++)
        {
            coefficients_grid[i][ii] = 0;
        }
    }
    diff_eq_system_t* result = (diff_eq_system_t*)malloc(sizeof(diff_eq_system_t));
    result->coefficients_grid = coefficients_grid;
    return result;
}

diff_eq_system_t* diff_eq_system_new_from_tree(const n_ary_tree_t const* tree_p)
{
    const uint32_t states_count = n_ary_tree_get_nodes_count(tree_p);
    const diff_eq_system_t* result = diff_eq_system_new(states_count);

    
    return result;
}

int main()
{
    uint32_t vertex_list_count_a = 3 + 2;
    system_graph_t graph = system_graph_new(vertex_list_count_a);
    printf("%d\n", graph.vertex_list_count);
    graph.adjacency_matrix[0][1] = true;
    graph.adjacency_matrix[1][2] = true;
    graph.adjacency_matrix[1][3] = true;
    graph.adjacency_matrix[2][4] = true;
    graph.adjacency_matrix[3][4] = true;
    system_graph_print(&graph);

    double* lambdas_array = (double*)malloc(sizeof(double) * vertex_list_count_a - 2);
    lambdas_array[0] = 0.01;
    lambdas_array[1] = 0.02;
    lambdas_array[2] = 0.03;
    printf("graph status: %d\n", system_graph_status_check(&graph));

    n_ary_tree_t* n_ary_tree = n_ary_tree_new_with_rule(data_transition_rule, &graph);
    n_ary_tree_print(n_ary_tree);
    printf("Hello world\n");
    n_ary_tree_dfs(n_ary_tree, print_tree_data, NULL, NULL);
    printf("count = %d\n", n_ary_tree_get_nodes_count(n_ary_tree));
}
