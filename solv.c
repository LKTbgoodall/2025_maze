/*
 * E89 Pedagogical & Technical Lab
 * project: solve file
 * created on:  2026-01-12 - 21:33 +0100
 * 1st author:  bastien.goodall
 * description: the file for left hand solve maze
 */

#include "maze.h"

static int get_target_pos(int pos, int dir, int width)
{
    if (dir == 0) {
        return (pos - (width + 1));
    }
    if (dir == 1) {
        return (pos + 1);
    }
    if (dir == 2) {
        return (pos + (width + 1));
    }
    return (pos - 1);
}

static void move_one_step(struct s_maze *maze, int *pos, int *dir)
{
    int left_dir;
    int target;

    left_dir = (*dir + 3) % 4;
    target = get_target_pos(*pos, left_dir, maze->width);
    if (maze->map[target] != '#') {
        *dir = left_dir;
        *pos = target;
        return;
    }
    target = get_target_pos(*pos, *dir, maze->width);
    if (maze->map[target] != '#') {
        *pos = target;
        return;
    }
    *dir = (*dir + 1) % 4;
}

static int find_start(const char *map)
{
    int i;

    i = 0;
    while (map[i] != '\0') {
        if (map[i] == 'S') {
            return (i);
        }
        i += 1;
    }
    return (-1);
}

void solve_maze(struct s_maze *maze)
{
    int pos;
    int dir;

    pos = find_start(maze->map);
    if (pos == -1) {
        return;
    }
    dir = 2;
    while (maze->map[pos] != 'G') {
        if (maze->map[pos] == '.') {
            maze->map[pos] = ' ';
        }
        move_one_step(maze, &pos, &dir);
    }
}
