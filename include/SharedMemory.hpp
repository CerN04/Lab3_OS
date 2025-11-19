#pragma once

#include <fcntl.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <unistd.h>


struct SharedData {
    char buff[1024];
    size_t length = 0;
    bool is_ready = false;
    int target_child = 0;  // 1 для child1, 2 для child2, 0 - нет данных
};

class SharedMemory {
    public:
        SharedMemory(const char* name, size_t size);
        ~SharedMemory();

        void *ptr() const;
        static void remove(const char* name);
    private:
        const char* name_;
        size_t size_;
        int fd_;
        void* ptr_ = MAP_FAILED;
};

class Semaphore {
    public:
        Semaphore(const char* name, unsigned int initial_value = 0);
        ~Semaphore();
        void wait();
        void post();
        static void remove(const char* name);
    private:
        const char* name_;
        sem_t* sem_ = SEM_FAILED;
};
