#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char* argv[]){

    int fd = open(argv[argc], O_RDONLY);
    if(fd == -1){
        perror("file not found: ");
        return 1;
    }

    int word_counter = 0;
    int buf[8192];
    int total_read = 0;

    while(total_read < sizeof(buf)){
        int n = read(fd, buf + total_read, sizeof(buf) - total_read);
        if(n == 0) break;
        total_read += n;
    }

    return 0;
}