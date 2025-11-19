#include <cstring>
#include <stdexcept>

#include "ProcessManager.h"
#include "SharedMemory.hpp"

int main(int argc, char *argv[]) {
    try {
        if (argc != 4) {
            std::cerr << "Usage: " << argv[0] << " <filename> <shared_memory_name> <semaphore_name>" << std::endl;
            return 1;
        }
        std::string output_filename = argv[1];
        std::string shm_mem_name = argv[2];
        std::string sem_name = argv[3];
        std::cout << "Child1 started with id: " << ProcessManager::Get_current_pid() << '\n' << std::endl;

        SharedMemory shm(shm_mem_name.c_str(), sizeof(SharedData));
        SharedData *shm_data = static_cast<SharedData *>(shm.ptr());
        Semaphore sem(sem_name.c_str(), 1);

        while (true) {
            sem.wait();
            if (shm_data->is_ready) {
                if (shm_data->target_child == 0) {
                    sem.post();
                    break;
                }

                if (shm_data->target_child == 1) {
                    std::string received_str(shm_data->buff, shm_data->length);
                    std::string result_str = RemoveVowels(received_str);
                    
                    if (!WriteFile(output_filename, result_str + "\n")) {
                        throw std::runtime_error("Child1 file writing fail");
                    }
                    shm_data->is_ready = false;
                    shm_data->target_child = 0;
                    }
                }
            sem.post();
        }
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}