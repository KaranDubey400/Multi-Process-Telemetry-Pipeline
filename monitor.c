#include "telemetry.h"
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <pthread.h>

int main() {
    int fd;
    SharedMem *shm;
    unsigned long last_seen = 0; 

    
    while ((fd = shm_open(SHM_NAME, O_RDWR, 0666)) < 0) {
        sleep(1);
    }

    shm = mmap(NULL, sizeof(*shm), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (shm == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    while (!shm->hdr.shutdown) {
       
        pthread_mutex_lock(&shm->notify_mtx);
        while (!shm->hdr.shutdown && shm->version == last_seen) {
         
            pthread_cond_wait(&shm->notify_cv, &shm->notify_mtx);
        }
        last_seen = shm->version; 
        pthread_mutex_unlock(&shm->notify_mtx);

        if (shm->hdr.shutdown) break;

        pthread_rwlock_rdlock(&shm->rwlock);

        printf("\n(version %lu)\n", last_seen);

        printf("Total events: %lu\n", shm->stats.total_events);
        printf("Global max Severity: %d\n", shm->stats.overall_max_severity);
        printf("Last event id: %lu\n", shm->stats.last_event_id);
        printf("Current List Size: %d\n", shm->hdr.count);

       
        struct { int id; uint64_t count; } top[5];
        for(int k=0; k<5; k++) { top[k].id = -1; top[k].count = 0; }

        for (int i = 0; i < MAX_SENSORS; i++) {
            uint64_t c = shm->stats.sensor[i].count;
            if (c == 0) continue;

            for(int k=0; k<5; k++) {
                if (c > top[k].count) {
                    for(int m=4; m>k; m--) {
                        top[m] = top[m-1];
                    }
                    top[k].id = i;
                    top[k].count = c;
                    break;
                }
            }
        }

        printf("Top 5 Sensors:\n");
        for(int k=0; k<5; k++) {
            if (top[k].id != -1) {
                int i = top[k].id;
                double avg = (shm->stats.sensor[i].count > 0) ? 
                             (shm->stats.sensor[i].sum / shm->stats.sensor[i].count) : 0.0;
                printf("  Sensor %d: count=%lu avg=%.2f\n", i + 1, shm->stats.sensor[i].count, avg);
            }
        }

        if (shm->stats.overall_max_severity >= 4) {
            printf(" high severity detected: %d\n", shm->stats.overall_max_severity);
        }

        pthread_rwlock_unlock(&shm->rwlock);
       
    }

    munmap(shm, sizeof(*shm));
    close(fd);
    return 0;
}