#ifndef GRAPH_LOGIC_H
#define GRAPH_LOGIC_H

#include "orm.h"

// Returns a JSON string that must be freed by caller
char* calc_shortest_path(int src_id, int dest_id, Building *buildings, int b_count, PathEdge *paths, int p_count);
char* calc_all_paths(int src_id, int dest_id, Building *buildings, int b_count, PathEdge *paths, int p_count);
char* calc_mst(Building *buildings, int b_count, PathEdge *paths, int p_count);

#endif
