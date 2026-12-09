#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    char buffer[100];
    const char message[] = "Hello! This is a file system call demonstration in Linux.\n";
    int fd = open("sampleFile.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }
    if (write(fd, message, sizeof(message) - 1) != (ssize_t)(sizeof(message) - 1)) {
        fprintf(stderr, "Write failed or incomplete.\n");
        close(fd);
        return 1;
    }
    if (close(fd) < 0) { perror("close"); return 1; }
    printf("Data written successfully.\n");
    fd = open("sampleFile.txt", O_RDONLY);
    if (fd < 0) { perror("open"); return 1; }
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead < 0) { perror("read"); close(fd); return 1; }
    buffer[bytesRead] = '\0';
    printf("\nContents of the file:\n");
    fflush(stdout);
    if (write(STDOUT_FILENO, buffer, (size_t)bytesRead) != bytesRead) {
        fprintf(stderr, "Output failed or incomplete.\n");
        close(fd);
        return 1;
    }
    if (close(fd) < 0) { perror("close"); return 1; }
    return 0;
}
