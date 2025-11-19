#include "SharedMemory.hpp"

#include <stdexcept>


SharedMemory::SharedMemory(const char* name, size_t size) : name_(name), size_(size) {
    fd_ = shm_open(name_, O_CREAT | O_RDWR, 0666);
    if (fd_ == -1) {
        throw std::runtime_error("shm_open fail");
    }
    if (ftruncate(fd_, size_) == -1) {
        throw std::runtime_error("ftruncate fail");
    }

    ptr_ = mmap(nullptr, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
    if (ptr_ == MAP_FAILED) {
        throw std::runtime_error("mmap fail");
    }
    close(fd_);
}

SharedMemory::~SharedMemory() {
    if (ptr_ != MAP_FAILED) {
        munmap(ptr_, size_);
    }
}

void *SharedMemory::ptr() const {
    return ptr_;
}

void SharedMemory::remove(const char* name) {
    shm_unlink(name);
}

Semaphore::Semaphore(const char* name, unsigned int initial_value) : name_(name) {
    sem_ = sem_open(name_, O_CREAT, 0666, initial_value);
    if (sem_ == SEM_FAILED) {
        throw std::runtime_error("sem_open fail");
    }
}

Semaphore::~Semaphore() {
    if (sem_ != SEM_FAILED) {
        sem_close(sem_);
    }
}

void Semaphore::wait() {
    if (sem_wait(sem_) == -1) {
        throw std::runtime_error("sem_wait fail");
    }
}

void Semaphore::post() {
    if (sem_post(sem_) == -1) {
        throw std::runtime_error("sem_post fail");
    }
}

void Semaphore::remove(const char* name) {
    sem_unlink(name);
}