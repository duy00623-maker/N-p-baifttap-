#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* worker(void* arg) {
    printf("Thread dang chay, ID = %lu\n", pthread_self());
    sleep(2);
    printf("Thread ket thuc\n");
    return NULL;
}

int main() {
    pthread_t tid;
    pthread_attr_t attr;
    size_t stacksize;

    // Bước 1: Khởi tạo đối tượng thuộc tính
    pthread_attr_init(&attr);

    // Bước 2: Lấy kích thước stack mặc định để xem
    pthread_attr_getstacksize(&attr, &stacksize);
    printf("Kich thuoc stack mac dinh: %zu bytes\n", stacksize);

    // Bước 3: Đặt kích thước stack tùy chỉnh (ví dụ 1MB)
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    pthread_attr_getstacksize(&attr, &stacksize);
    printf("Kich thuoc stack sau khi thay doi: %zu bytes\n", stacksize);

    // Bước 4: Đặt thread ở trạng thái "detached"
    // Thread detached sẽ tự động giải phóng tài nguyên khi kết thúc,
    // main không cần (và không thể) gọi pthread_join() với nó.
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    // Bước 5: Tạo thread với thuộc tính đã cấu hình
    pthread_create(&tid, &attr, worker, NULL);

    // Vì thread là "detached" nên không gọi pthread_join()
    // Thay vào đó chờ một khoảng thời gian để quan sát log
    sleep(3);
    printf("Main ket thuc chuong trinh\n");

    // Hủy đối tượng thuộc tính khi không dùng nữa
    pthread_attr_destroy(&attr);

    return 0;
}
