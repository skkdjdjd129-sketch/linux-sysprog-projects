#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <errno.h>

int main(int argc, char* argv[]){
    if(argc < 2){
        printf("error in the specified file");
        return 1;
    }
    int fd = open(argv[argc - 1], O_RDONLY);
    if(fd == -1){
        perror("file not found");
        return 1;
    }

    char buf[8193] = {0};
    int total_read = 0;

    while(total_read < sizeof(buf)){
        int n = read(fd, buf + total_read, sizeof(buf) - total_read);
        if(n == -1 && errno == EINTR) continue;
        else if(n == -1){
            printf("reading error");
            return 1;
        }
        if(n == 0) break;
        total_read += n;
    }

    close(fd);

    if(total_read == 8193){
        printf("invalid file size");
        return 1;
    }

    int word_counter = 0;
    int string_counter = 0;
    int flag = 0;

    for(int i = 0; i < total_read; i++){
        if(isspace((unsigned char)buf[i]) == 0) flag = 1;
        if(isspace((unsigned char)buf[i]) != 0 && flag == 1) {
            word_counter++;
            flag = 0;
        }
        if(buf[i] == '\n') string_counter++;
    }

    if(flag) word_counter++;

    printf("Quantity bytes: %d\n", total_read);
    printf("Quantity words: %d\n", word_counter);
    printf("Quantity strings: %d\n", string_counter);

    return 0;
}