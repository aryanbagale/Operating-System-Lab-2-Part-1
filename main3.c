#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

void child_process();

/* parent process */
int main(void)
{
    int pid;
    int i;

    /* fork two child processes */
    for (i = 0; i < 2; i++) {
        pid = fork();              /* create child */
        if (pid == 0) {
            /* In child process */
            child_process();
        } else if (pid < 0) {
            /* fork failed */
            perror("fork failed");
            exit(1);
        }
        /* In parent: loop continues to fork second child */
    }

    /* parent waits for both children to complete */
    for (i = 0; i < 2; i++) {
        int status;
        int completed_pid = wait(&status);
        printf("Child Pid: %d has completed with exit status: %d\n",
               completed_pid, status);
    }

    return 0;
}

/* run one child process */
void child_process()
{
    int pid = getpid();
    int parent_pid = getppid();

    /* seed random number generator uniquely per child */
    srandom((unsigned int)(time(NULL) ^ pid));

    /* choose random iteration count 1..30 */
    int n = 1 + (int)(random() % 30);
    int i;

    for (i = 0; i < n; i++) {
        /* random sleep time 1..10 seconds */
        int t = 1 + (int)(random() % 10);

        printf("Child Pid: %d is going to sleep for %d seconds!\n", pid, t);
        sleep(t);
        printf("Child Pid: %d is awake!\nWhere is my Parent: %d?\n",
               pid, parent_pid);
    }

    /* child terminates when done */
    exit(0);
}
