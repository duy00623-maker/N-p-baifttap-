#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Biến toàn cục
int x1 = 2, x2 = 3, x3 = 4, x4 = 5, x5 = 6, x6 = 7;
int w, v, y, z, ans;

// Semaphore điều kiện phụ thuộc
sem_t sem_a;   // a xong -> báo cho e, f (cần w)
sem_t sem_b;   // b xong -> báo cho c, d (cần v)
sem_t sem_c;   // c xong -> báo cho e (cần y)
sem_t sem_d;   // d xong -> báo cho f (cần z)
sem_t sem_e;   // e xong -> báo cho g (cần y cuối)
sem_t sem_f;   // f xong -> báo cho g (cần z cuối)

void* task_a(void* arg) {
    w = x1 * x2;
    printf("(a) w = x1*x2 = %d\n", w);
    sem_post(&sem_a);
    sem_post(&sem_a); // cấp cho cả e và f
    return NULL;
}

void* task_b(void* arg) {
    v = x3 * x4;
    printf("(b) v = x3*x4 = %d\n", v);
    sem_post(&sem_b);
    sem_post(&sem_b); // cấp cho cả c và d
    return NULL;
}

void* task_c(void* arg) {
    sem_wait(&sem_b); // chờ v được tính
    y = v * x5;
    printf("(c) y = v*x5 = %d\n", y);
    sem_post(&sem_c);
    return NULL;
}

void* task_d(void* arg) {
    sem_wait(&sem_b); // chờ v được tính
    z = v * x6;
    printf("(d) z = v*x6 = %d\n", z);
    sem_post(&sem_d);
    return NULL;
}

void* task_e(void* arg) {
    sem_wait(&sem_a); // chờ w
    sem_wait(&sem_c); // chờ y (từ c)
    y = w * y;
    printf("(e) y = w*y = %d\n", y);
    sem_post(&sem_e);
    return NULL;
}

void* task_f(void* arg) {
    sem_wait(&sem_a); // chờ w
    sem_wait(&sem_d); // chờ z (từ d)
    z = w * z;
    printf("(f) z = w*z = %d\n", z);
    sem_post(&sem_f);
    return NULL;
}

void* task_g(void* arg) {
    sem_wait(&sem_e); // chờ y cuối
    sem_wait(&sem_f); // chờ z cuối
    ans = y + z;
    printf("(g) ans = y+z = %d\n", ans);
    return NULL;
}

int main() {
    pthread_t ta, tb, tc, td, te, tf, tg;

    // Khởi tạo semaphore (pshared=0: dùng chung tiến trình, value=0)
    sem_init(&sem_a, 0, 0);
    sem_init(&sem_b, 0, 0);
    sem_init(&sem_c, 0, 0);
    sem_init(&sem_d, 0, 0);
    sem_init(&sem_e, 0, 0);
    sem_init(&sem_f, 0, 0);

    // Tạo 7 thread tương ứng 7 lệnh (a) -> (g)
    pthread_create(&ta, NULL, task_a, NULL);
    pthread_create(&tb, NULL, task_b, NULL);
    pthread_create(&tc, NULL, task_c, NULL);
    pthread_create(&td, NULL, task_d, NULL);
    pthread_create(&te, NULL, task_e, NULL);
    pthread_create(&tf, NULL, task_f, NULL);
    pthread_create(&tg, NULL, task_g, NULL);

    // Chờ tất cả thread hoàn thành
    pthread_join(ta, NULL);
    pthread_join(tb, NULL);
    pthread_join(tc, NULL);
    pthread_join(td, NULL);
    pthread_join(te, NULL);
    pthread_join(tf, NULL);
    pthread_join(tg, NULL);

    // Hủy semaphore
    sem_destroy(&sem_a);
    sem_destroy(&sem_b);
    sem_destroy(&sem_c);
    sem_destroy(&sem_d);
    sem_destroy(&sem_e);
    sem_destroy(&sem_f);

    printf("\nKet qua cuoi cung: ans = %d\n", ans);
    return 0;
}
