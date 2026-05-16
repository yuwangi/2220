#ifndef ORM_H
#define ORM_H

typedef struct {
    int id;
    char name[128];
    char description[256];
    int x;
    int y;
} Building;

typedef struct {
    int id;
    int source_id;
    int target_id;
    int weight;
} PathEdge;

int Building_findAll(Building **out_buildings);
int PathEdge_findAll(PathEdge **out_paths);

#endif
