#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

pid_t child_pid = -1;

// Hàm xử lý tín hiệu SIGINT (khi người dùng nhấn CTRL+C)
void handle_sigint(int sig) {
    if (child_pid > 0) {
        kill(child_pid, SIGTERM);   // Yêu cầu tắt tiến trình con (vim)
        waitpid(child_pid, NULL, 0);
    }
    printf("\nYou are pressed CTRL+C! Goodbye!\n");
    exit(0);
}

int main() {
    char *user = getenv("USER");
    if (user == NULL) user = "Student";

    // a. In dòng chào
    printf("Welcome to IT007, I am %s!\n", user);

    // Đăng ký hàm xử lý CTRL+C cho tiến trình cha
    signal(SIGINT, handle_sigint);

    child_pid = fork();

    if (child_pid == 0) {
        // b. Tiến trình con: mở file abcd.txt bằng vim
        execlp("vim", "vim", "abcd.txt", (char*)NULL);
        perror("execlp that bai");
        exit(1);
    } else if (child_pid > 0) {
        // Tiến trình cha chờ vim đóng bình thường (gõ :q trong vim)
        waitpid(child_pid, NULL, 0);
        printf("vim da dong binh thuong.\n");
    } else {
        perror("fork that bai");
        exit(1);
    }

    return 0;
}
