/*
 * E89 Pedagogical & Technical Lab
 * project: main file
 * created on:  2026-01-12 - 21:30 +0100
 * 1st author:  bastien.goodall
 * description: the main file for maze
 */

#include <unistd.h>
#include <stdlib.h>
#include "maze.h"

int main(int argc, char **argv)
{
    struct maze maze;

    if (argc != 2) {
        write(1, "Usage: ./maze <filename>\n", 25);
        return (1);
    }
    maze.map = load_file(argv[1]);
    if (!maze.map) {
        write(1, "Error: cannot read file\n", 24);
        return (1);
    }
    if (get_map_dimensions(&maze) == -1) {
        write(1, "Error: invalid map\n", 19);
        free(maze.map);
        return (1);
    }
    if (solve_maze(&maze) == -1) {
        write(1, "No solution to maze.\n", 21);
        free(maze.map);
        return (1);
    }
    stu_putstr("width: ");
    stu_putnbr(maze.width);
    stu_putstr(", height: ");
    stu_putnbr(maze.height);
    stu_putstr("\n");
    stu_putstr(maze.map);
    free(maze.map);
    return (0);
}
