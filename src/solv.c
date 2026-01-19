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

void solve_maze(struct maze *maze)
{
    struct point pos;
    enum direction dir;
    int idx;

    pos = find_start(maze);
    if (pos.x == -1) {
        return;
    }
    dir = SOUTH;
    idx = get_index(maze, pos);
    while (maze->map[idx] != 'G') {
        if (maze->map[idx] == '.') {
            maze->map[idx] = ' ';
        }
        move_one_step(maze, &pos, &dir);
        idx = get_index(maze, pos);
    }
}
