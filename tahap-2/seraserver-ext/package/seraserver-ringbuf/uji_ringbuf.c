#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int fd;
    char read_buf[1024];
    ssize_t n;
    const char *msg = (argc > 1) ? argv[1] : "Log Uji Server Web/File SeraServer OS [Token: KEL02-SERA-2026]\n";

    printf("=== Pengujian Character Device /dev/seraserver (B3) ===\n");
    fd = open("/dev/seraserver", O_RDWR);
    if (fd < 0) {
        perror("Gagal membuka /dev/seraserver (pastikan modprobe seraserver_ringbuf sudah dijalankan)");
        return 1;
    }

    printf("[WRITE] Menulis log ke ring buffer: %s", msg);
    write(fd, msg, strlen(msg));

    memset(read_buf, 0, sizeof(read_buf));
    n = read(fd, read_buf, sizeof(read_buf) - 1);
    if (n > 0) {
        printf("[READ]  Isi ring buffer (%zd byte):\n%s\n", n, read_buf);
    }

    close(fd);
    return 0;
}
