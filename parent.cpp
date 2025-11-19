#include <cstring>
#include <exception>
#include <iostream>

#include "ProcessManager.h"
#include "SharedMemory.hpp"


int main() {
    try {
        std::string filename1, filename2;

        std::cout << "Hello from ProgramLabOSVar19v1! \nFirst, enter the name of the first file! \nRemember, name can only "
                     "consist of latin letters, numbers, and a symbol _!\n" << std::endl;
        std::getline(std::cin, filename1);
        if (!IsFileNameGood(filename1)) {
            throw std::invalid_argument("String must consist only 'a'-'Z' && '0'-'9' && '_'!");
        }
        std::cout << "Then enter the name of the second file! The rules are same!\n" << std::endl;
        std::getline(std::cin, filename2);
        if (!IsFileNameGood(filename2)) {
            throw std::invalid_argument("String must consist only 'a'-'Z' && '0'-'9' && '_'!");
        }

        SharedMemory shm("/sh_mem", sizeof(SharedData));
        SharedData *shm_data = static_cast<SharedData *>(shm.ptr());

        shm_data->is_ready = false;
        shm_data->length = 0;
        shm_data->target_child = 0;
        Semaphore sem_mutex("/sem_mutex", 1);

        char *child1_argv[] = {const_cast<char *>("./child1"), const_cast<char *>(filename1.c_str()),
            const_cast<char *>("/sh_mem"),
            const_cast<char *>("/sem_mutex"),
            nullptr};
        char *child2_argv[] = {const_cast<char *>("./child2"),
            const_cast<char *>(filename2.c_str()),
            const_cast<char *>("/sh_mem"),
            const_cast<char *>("/sem_mutex"),
            nullptr};

        pid_t pid1, pid2;

        pid1 = ProcessManager::Create_process();
        if (pid1 == 0) {
            ProcessManager::ChangeProcess("./child1", child1_argv, nullptr);
        }

        pid2 = ProcessManager::Create_process();
        if (pid2 == 0) {
            ProcessManager::ChangeProcess("./child2", child2_argv, nullptr);
        }

        std::cout << "Parent started with id: " << ProcessManager::Get_current_pid() << '\n' << std::endl;
        std::cout << "Now you can enter lines that are 80 procent likely to end up in the first file and 20 procent likely "
                     "to end up in the second file!\n" << std::endl;
        std::cout << "Enter will ending when you enter STOP" << std::endl;

        srand(time(NULL) + ProcessManager::Get_current_pid());

        std::string current_string;
        std::getline(std::cin, current_string);
        while (current_string != "STOP") {
            int res = rand() % 100;
            sem_mutex.wait();
            shm_data->length = current_string.size();
            std::strncpy(shm_data->buff, current_string.c_str(), sizeof(shm_data->buff) - 1);
            shm_data->buff[sizeof(shm_data->buff) - 1] = '\0';
            
            if (res < 80) {
                shm_data->target_child = 1;
            } else {
                shm_data->target_child = 2;
            }
            
            shm_data->is_ready = true;
            sem_mutex.post();
            
            std::getline(std::cin, current_string);
        }

        sem_mutex.wait();
        shm_data->length = 0;
        shm_data->target_child = 0;
        shm_data->is_ready = true;
        sem_mutex.post();

        ProcessManager::Wait_for_child(pid1);
        ProcessManager::Wait_for_child(pid2);

        SharedMemory::remove("/sh_mem");
        Semaphore::remove("/sem_mutex");

    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }

    return 0;
}