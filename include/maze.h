/* -
*  E89 Pedagogical & Technical Lab
*  project: header
*  created on:  2026-01-12 - 21:32 +0100
*  1st author:  bastien.goodall
*  description: the header file for maze
*/

#ifndef MAZE_H_
#define MAZE_H_

enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

struct point {
    int x;
    int y;
};

struct maze {
    char *map;
    int width;
    int height;
};

char *load_file(const char *path);
int get_map_dimensions(struct maze *maze);

void solve_maze(struct maze *maze);

void stu_putstr(const char *str);
void stu_putnbr(int nb);
int stu_strlen_to_sep(const char *str, char sep);

#endif
