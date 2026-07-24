#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main()
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return 1;
    }

    if (pid == 0)
    {
        printf("Child started. PID: %d\n", getpid());

        sleep(10);

        printf("Child completed.\n");
        exit(0);
    }
    else
    {
        int status;
        int seconds = 0;

        while (seconds < 5)
        {
            pid_t result = waitpid(pid, &status, WNOHANG);

            if (result == pid)
            {
                printf("Child completed normally.\n");
                return 0;
            }

            printf("Parent is monitoring child.\n");
            sleep(1);
            seconds++;
        }

        printf("Child is unresponsive. Sending SIGTERM.\n");

        kill(pid, SIGTERM);

        waitpid(pid, &status, 0);

        printf("Child terminated and collected.\n");
    }

    return 0;
}
