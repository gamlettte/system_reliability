#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#ifndef __SYSTEM_GRAPH_H__
#define __SYSTEM_GRAPH_H__

typedef struct system_graph_t {
    uint32_t vertex_list_count;
    bool** adjacency_matrix;
} system_graph_t;

system_graph_t system_graph_new(uint32_t vertex_list_count_a);

void system_graph_deep_copy(system_graph_t* graph_source_p,
                            system_graph_t** graph_target_p);

void system_graph_print(system_graph_t* graph);

bool system_graph_status_check(system_graph_t* graph);

#endif /*__SYSTEM_GRAPH_H__*/
