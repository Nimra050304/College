#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    } else if (pid == 0) {
        printf("Child Process Created.\nChild PID: %ld\n", (long)getpid());
        printf("Child process executing ls command:\n");
        fflush(stdout);
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("Exec failed");
        _exit(1);
    } else {
        printf("Parent Process.\nParent PID: %ld\n", (long)getpid());
        fflush(stdout);
        int status;
        if (wait(&status) == -1) {
            perror("Wait failed");
            return 1;
        }
        printf("Child process completed.\nParent process resumes execution.\n");
        return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
    }
}
