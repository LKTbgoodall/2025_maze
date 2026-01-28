/*
 * E89 Pedagogical & Technical Lab
 * project: solve file
 * created on:  2026-01-12 - 21:33 +0100
 * 1st author:  bastien.goodall
 * description: the file for left hand solve maze
 */

#include "maze.h"

static int get_index(struct maze *maze, struct point p)
{
    return (p.y * (maze->width + 1) + p.x);
}

static struct point get_target(struct point p, enum direction dir)
{
    if (dir == NORTH) {
        p.y -= 1;
    } else if (dir == SOUTH) {
        p.y += 1;
    } else if (dir == EAST) {
        p.x += 1;
    } else if (dir == WEST) {
        p.x -= 1;
    }
    return (p);
}

static int is_valid(struct maze *maze, struct point p)
{
    int idx;

    if (p.x < 0 || p.x >= maze->width) {
        return (0);
    }
    if (p.y < 0 || p.y >= maze->height) {
        return (0);
    }
    idx = get_index(maze, p);
    if (maze->map[idx] == '#') {
        return (0);
    }
    return (1);
}

static void move_one_step(struct maze *maze,
                          struct point *pos,
                          enum direction *dir)
{
    enum direction left;
    struct point target;

    left = (*dir + 3) % 4;
    target = get_target(*pos, left);
    if (is_valid(maze, target)) {
        *dir = left;
        *pos = target;
        return;
    }
    target = get_target(*pos, *dir);
    if (is_valid(maze, target)) {
        *pos = target;
        return;
    }
    *dir = (*dir + 1) % 4;
}

static struct point find_start(struct maze *maze)
{
    struct point p;
    int idx;

    p.y = 0;
    while (p.y < maze->height) {
        p.x = 0;
        while (p.x < maze->width) {
            idx = get_index(maze, p);
            if (maze->map[idx] == 'S') {
                return (p);
            }
            p.x += 1;
        }
        p.y += 1;
    }
    p.x = -1;
    return (p);
}

static void clean_map(struct maze *maze, struct point start)
{
    int i;
    int idx;

    i = 0;
    while (maze->map[i] != '\0') {
        if (maze->map[i] >= '1' && maze->map[i] <= '4') {
            maze->map[i] = ' ';
        }
        i += 1;
    }
    idx = get_index(maze, start);
    maze->map[idx] = 'S';
}

int solve_maze(struct maze *maze)
{
    struct point pos;
    enum direction dir;
    int idx;
    struct point start;

    start = find_start(maze);
    pos = start;
    if (pos.x == -1)
        return (-1);
    dir = SOUTH;
    idx = get_index(maze, pos);
    while (maze->map[idx] != 'G') {
        if (maze->map[idx] == 'S' || maze->map[idx] == '.' ||
            maze->map[idx] == ' ')
            maze->map[idx] = '0';
        if (maze->map[idx] >= '0' && maze->map[idx] <= '4')
            maze->map[idx] += 1;
        if (maze->map[idx] > '4')
            return (-1);
        move_one_step(maze, &pos, &dir);
        idx = get_index(maze, pos);
    }
    clean_map(maze, start);
    return (0);
}
