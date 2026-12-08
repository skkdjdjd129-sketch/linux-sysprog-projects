#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <errno.h>

int main(int argc, char* argv[]){
    if(argc < 2){
        fprintf(stderr, "error in the specified file\n");
        return 1;
    }
    int fd = open(argv[1], O_RDONLY);
    if(fd == -1){
        perror("file not found");
        return 1;
    }

    char buf[8192];
    ssize_t total_read = 0;
    ssize_t word_counter = 0;
    ssize_t line_counter = 0;
    int flag = 0;

    while(1){
        ssize_t n = read(fd, buf, sizeof(buf));
        if(n == -1) {
            if(errno == EINTR) continue;
            else{
            perror("reading error");
            close(fd);
            return 1;
            }
        }
        if(n == 0) break;
        total_read += n;
        for(ssize_t i = 0; i < n; i++){
            if(isspace((unsigned char)buf[i]) == 0) flag = 1;
            if(isspace((unsigned char)buf[i]) != 0 && flag == 1) {
                word_counter++;
                flag = 0;
            }
            if(buf[i] == '\n') line_counter++;
        }
    }

    close(fd);

    if(flag) word_counter++;

    printf("%zd %zd %zd %s\n", line_counter, word_counter, total_read, argv[1]);

    return 0;
}