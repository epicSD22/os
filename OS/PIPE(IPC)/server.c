#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    char message[100];
    char response[200];
    int fd_write = open("fifo_s2c", O_WRONLY);
    int fd_read = open("fifo_c2s", O_RDONLY);

    if (fd_write == -1 || fd_read == -1) {
        perror("FIFO open error");
        exit(1);
    }

    printf("Server Started...\n");

    while (1) {
        printf("Enter message for client (type 'exit' to quit): ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;

        write(fd_write, message, strlen(message) + 1);
        if (strcmp(message, "exit") == 0)
            break;

        read(fd_read, response, sizeof(response));
        printf("Server received: %s\n\n", response);
    }

    close(fd_write);
    close(fd_read);
    return 0;
}
