#include "system_graph.h"

system_graph_t system_graph_new(uint32_t vertex_list_count_a)
{
    bool** adjacency_matrix_a = (bool**)malloc(vertex_list_count_a * sizeof(bool*));
    for (uint32_t i = 0; i < vertex_list_count_a; i++)
    {
        adjacency_matrix_a[i] = (bool*)malloc(vertex_list_count_a * sizeof(bool));
    }

    system_graph_t graph = {
        .vertex_list_count = vertex_list_count_a,
        .adjacency_matrix = adjacency_matrix_a
    };
    return graph;
}

void system_graph_deep_copy(system_graph_t* graph_source_p,
                            system_graph_t** graph_target_p)
{
    bool** adjacency_matrix_a = (bool**)malloc(graph_source_p->vertex_list_count * sizeof(bool*));
    for (uint32_t i = 0; i < graph_source_p->vertex_list_count; i++)
    {
        adjacency_matrix_a[i] = (bool*)malloc(graph_source_p->vertex_list_count * sizeof(bool));
        for (uint32_t ii = 0; ii < graph_source_p->vertex_list_count; ii++)
        {
            adjacency_matrix_a[i][ii] = graph_source_p->adjacency_matrix[i][ii];
        }
    }

    system_graph_t* new_graph_p = (system_graph_t*)malloc(sizeof(system_graph_t*));
    new_graph_p->vertex_list_count = graph_source_p->vertex_list_count,
    new_graph_p->adjacency_matrix = adjacency_matrix_a;

    *graph_target_p = new_graph_p;
    return;
}

void system_graph_print(system_graph_t* graph)
{
    printf("Here is a graph\n");
    printf("vertex count %d\n", graph->vertex_list_count);
    printf("adjacency_matrix:\n");
    printf("\\ ");
    for (uint32_t i = 0; i < graph->vertex_list_count; i++)
    {
        printf("%d ", i);
    }
    printf("\n");
    for (uint32_t i = 0; i < graph->vertex_list_count; i++)
    {
        printf("%d ", i);   
        for (uint32_t ii = 0; ii < graph->vertex_list_count; ii++)
        {
            printf("%d ", graph->adjacency_matrix[i][ii]);
        }
        printf("\n");
    }
    printf("adjacency_matrix end\n");
    printf("End of graph\n");
}

bool system_graph_status_check(system_graph_t* graph)
{
    uint32_t* vertex_queue = (uint32_t*)malloc(graph->vertex_list_count * sizeof(uint32_t));
    vertex_queue[0] = 0;
    uint32_t left_queue_border = 0;
    uint32_t right_queue_border = 1;

    bool* visited_list = (bool*)malloc(graph->vertex_list_count * sizeof(bool));
    visited_list[0] = true;

    do {
        uint32_t current_vertex = vertex_queue[left_queue_border];
        visited_list[current_vertex] = true;
        for(uint32_t i = 0; i < graph->vertex_list_count; i++)
        {
            if(graph->adjacency_matrix[current_vertex][i] == true && visited_list[i] == false)
            {
                vertex_queue[right_queue_border] = i;
                right_queue_border++;
            }
        }
        left_queue_border++;
    }
    while(left_queue_border != right_queue_border);

    bool result = visited_list[graph->vertex_list_count - 1];

    free(vertex_queue);
    free(visited_list);

    return result;
}
