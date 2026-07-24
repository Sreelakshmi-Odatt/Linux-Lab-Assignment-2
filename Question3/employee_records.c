#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

struct Employee
{
    int id;
    char name[30];
    float salary;
};

int main()
{
    int fd;

    struct Employee emp1 = {1, "Anu", 40000};
    struct Employee emp2 = {2, "Rahul", 45000};
    struct Employee emp3 = {3, "Meera", 50000};

    fd = open("employees.dat", O_CREAT | O_RDWR | O_TRUNC, 0644);

    if(fd < 0)
    {
        printf("File cannot be opened.\n");
        return 1;
    }

    write(fd, &emp1, sizeof(emp1));
    write(fd, &emp2, sizeof(emp2));
    write(fd, &emp3, sizeof(emp3));

    printf("Employee records written.\n");

    struct Employee update = {2, "Rahul", 48000};

    lseek(fd, sizeof(struct Employee), SEEK_SET);
    write(fd, &update, sizeof(update));

    printf("Employee 2 updated.\n");

    struct Employee temp;

    lseek(fd, 2 * sizeof(struct Employee), SEEK_SET);
    read(fd, &temp, sizeof(temp));

    printf("Retrieved Record:\n");
    printf("%d %s %.2f\n", temp.id, temp.name, temp.salary);

    close(fd);

    printf("File closed.\n");

    return 0;
}
