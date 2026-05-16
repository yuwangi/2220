#include "orm.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static Building seed_buildings[] = {
    {1, "校门", "校园的正门", 15, 80},
    {2, "行政楼", "学校行政办公区域", 30, 75},
    {3, "第一教学楼", "主要教学区域之一", 45, 63},
    {4, "图书馆", "学校主图书馆", 50, 41},
    {5, "第二教学楼", "理科试验教学区", 30, 36},
    {6, "学生食堂", "第一餐饮中心", 18, 46},
    {7, "体育馆", "室内体育活动中心", 65, 36},
    {8, "学生宿舍区", "本科生生活园区", 20, 25},
    {9, "实验中心", "综合实验大楼", 55, 58},
    {10, "艺术中心", "学生活动与表演场所", 40, 25}
};

static PathEdge seed_paths[] = {
    {1, 1, 2, 100},
    {2, 1, 6, 150},
    {3, 2, 3, 120},
    {4, 2, 6, 80},
    {5, 3, 4, 90},
    {6, 3, 9, 110},
    {7, 4, 5, 130},
    {8, 4, 7, 100},
    {9, 4, 9, 80},
    {10, 5, 6, 120},
    {11, 5, 8, 90},
    {12, 5, 10, 70},
    {13, 6, 8, 140},
    {14, 7, 9, 160},
    {15, 8, 10, 110},
    {16, 4, 10, 150}
};

int Building_findAll(Building **out_buildings) {
    int count = sizeof(seed_buildings) / sizeof(seed_buildings[0]);
    *out_buildings = (Building*)malloc(sizeof(Building) * count);
    if (*out_buildings) {
        memcpy(*out_buildings, seed_buildings, sizeof(Building) * count);
    }
    return count;
}

int PathEdge_findAll(PathEdge **out_paths) {
    int count = sizeof(seed_paths) / sizeof(seed_paths[0]);
    *out_paths = (PathEdge*)malloc(sizeof(PathEdge) * count);
    if (*out_paths) {
        memcpy(*out_paths, seed_paths, sizeof(PathEdge) * count);
    }
    return count;
}
