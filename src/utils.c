/*
 * E89 Pedagogical & Technical Lab
 * project: utils file
 * created on:  2026-01-12 - 21:33 +0100
 * 1st author:  bastien.goodall
 * description: the file with all primary function
 */

#include <unistd.h>

void stu_putchar(char c)
{
    write(1, &c, 1);
}

void stu_putstr(const char *str)
{
    int i;

    i = 0;
    while (str[i] != '\0') {
        i += 1;
    }
    write(1, str, i);
}

void stu_putnbr(int nb)
{
    if (nb < 0) {
        stu_putchar('-');
        nb = nb * -1;
    }
    if (nb >= 10) {
        stu_putnbr(nb / 10);
    }
    stu_putchar(nb % 10 + '0');
}

int stu_strlen_to_sep(const char *str, char sep)
{
    int i;

    i = 0;
    while (str[i] != '\0' && str[i] != sep) {
        i += 1;
    }
    return (i);
}
