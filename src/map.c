/*
 * E89 Pedagogical & Technical Lab
 * project: map file
 * created on:  2026-01-12 - 21:31 +0100
 * 1st author:  bastien.goodall
 * description: a file for load txt map and valid prgrm
 */

#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include "maze.h"

char *load_file(const char *path)
{
    struct stat sb;
    char *buffer;
    int fd;

    if (stat(path, &sb) == -1) {
        return (NULL);
    }
    buffer = malloc(sizeof(char) * (sb.st_size + 1));
    if (!buffer) {
        return (NULL);
    }
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        free(buffer);
        return (NULL);
    }
    read(fd, buffer, sb.st_size);
    buffer[sb.st_size] = '\0';
    close(fd);
    return (buffer);
}

static int check_rect(struct s_maze *maze)
{
    int i;
    int current_w;

    i = 0;
    while (maze->map[i] != '\0') {
        if (maze->map[i] == '\n') {
            current_w = stu_strlen_to_sep(&maze->map[i + 1], '\n');
            if (maze->map[i + 1] != '\0' && current_w != maze->width) {
                return (-1);
            }
        }
        i += 1;
    }
    return (0);
}

int get_map_dimensions(struct s_maze *maze)
{
    int i;

    if (!maze->map || maze->map[0] == '\0') {
        return (-1);
    }
    maze->width = stu_strlen_to_sep(maze->map, '\n');
    maze->height = 0;
    if (maze->width > 0) {
        maze->height = 1;
    }
    i = 0;
    while (maze->map[i] != '\0') {
        if (maze->map[i] == '\n' && maze->map[i + 1] != '\0') {
            maze->height += 1;
        }
        i += 1;
    }
    if (check_rect(maze) == -1) {
        return (-1);
    }
    return (0);
}
