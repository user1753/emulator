#include "instructions.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

void load_memory(const char* file_name, memory& RAM, uint32_t x[32], uint32_t& pc) {
    FILE* file = fopen(file_name, "rb");
    if(!file) return;

    uint32_t regs[32];
    if(fread(regs, sizeof(uint32_t), 32, file) != 32) {
        fclose(file);
        return;
    }

    pc = regs[0];
    x[0] = 0;
    for(int i = 1; i < 32; i++)
        x[i] = regs[i];

    while(true) {
        uint32_t addr, size;

        if(fread(&addr, sizeof(uint32_t), 1, file) != 1)
            break;
        if(fread(&size, sizeof(uint32_t), 1, file) != 1)
            break;

        if(addr + size > MEMORY_SIZE) {
            fclose(file);
            return;
        }

        if(fread(&RAM.mem[addr], 1, size, file) != size) {
            fclose(file);
            return;
        }
    }
    fclose(file);
}

void save_results(char* file_name, uint32_t out_addr, uint32_t out_size, process& proc) {
    uint32_t arr[32];
    arr[0] = proc.pc;
    for(int i = 1; i < 32; i++)
        arr[i] = proc.x[i];

    FILE* file = fopen(file_name, "wb");
    if(!file) return;

    if(fwrite(arr, sizeof(uint32_t), 32, file) != 32) {
        fclose(file);
        return;
    }

    if(fwrite(&out_addr, sizeof(uint32_t), 1, file) != 1) {
        fclose(file);
        return;
    }
    if(fwrite(&out_size, sizeof(uint32_t), 1, file) != 1) {
        fclose(file);
        return;
    }

    if(out_addr + out_size > MEMORY_SIZE) {
        fclose(file);
        return;
    }
    if(fwrite(&proc.RAM.mem[out_addr], 1, out_size, file) != out_size) {
        fclose(file);
        return;
    }
    fclose(file);
}

void get_results(process& proc, double& hit_rate, double& instr_hit_rate, double& data_hit_rate,
                 uint32_t& instr_access, uint32_t& instr_hit, uint32_t& data_access, uint32_t& data_hit) {
    instr_hit = proc.Cache.instr_hits;
    instr_access = proc.Cache.instr_access;
    data_hit = proc.Cache.data_hits;
    data_access = proc.Cache.data_access;

    hit_rate = (double(instr_hit + data_hit) / double(instr_access + data_access)) * double(100);
    instr_hit_rate = (double(instr_hit) / double(instr_access)) * double(100);
    data_hit_rate = (double(data_hit) / double(data_access)) * double(100);
}

int main(int argc, char* argv[]) {
    char* in_file;
    char* out_file;
    bool output_special = false;
    uint32_t out_addr = 0;
    uint32_t out_size = 0;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "-i") {
            if(i + 1 >= argc) {
                cout << "Incorrect input\n";
                return 1;
            }
            in_file = argv[++i];
        }
        else if (arg == "-o") {
            if (i + 3 >= argc) {
                cout << "Incorrect input\n";
                return 1;
            }
            out_file = argv[++i];

            out_addr = std::strtoul(argv[++i], nullptr, 0);
            out_size = std::strtoul(argv[++i], nullptr, 0);

            output_special = true;
        }
    }

    uint32_t x_lru[32], pc_lru;
    memory RAM_lru;
    load_memory(in_file, RAM_lru, x_lru, pc_lru);
    uint32_t x_bplru[32], pc_bplru;
    memory RAM_bplru;
    load_memory(in_file, RAM_bplru, x_bplru, pc_bplru);
    
    cache Cache_lru = cache(true);
    cache Cache_plru = cache(false);

    process emul_lru = process(RAM_lru, Cache_lru, x_lru, pc_lru);
    process emul_bplru = process(RAM_bplru, Cache_plru, x_bplru, pc_bplru);

    emul_lru.emulate_process();
    emul_bplru.emulate_process();

    double hit_rate_lru, instr_hit_rate_lru, data_hit_rate_lru;
    uint32_t instr_access_lru, instr_hit_lru, data_access_lru, data_hit_lru;
    get_results(emul_lru, hit_rate_lru, instr_hit_rate_lru, data_hit_rate_lru, instr_access_lru, instr_hit_lru, data_access_lru, data_hit_lru);

    double hit_rate_bplru, instr_hit_rate_bplru, data_hit_rate_bplru;
    uint32_t instr_access_bplru, instr_hit_bplru, data_access_bplru, data_hit_bplru;
    get_results(emul_bplru, hit_rate_bplru, instr_hit_rate_bplru, data_hit_rate_bplru, instr_access_bplru, instr_hit_bplru, data_access_bplru, data_hit_bplru);

    printf("| replacement | hit_rate | instr_hit_rate | data_hit_rate | instr_access |  instr_hit   | data_access  |   data_hit   |\n");
    printf("| :---------- | :------: | -------------: | ------------: | -----------: | -----------: | -----------: | -----------: |\n");
    printf("| LRU         | %3.4f%% |       %3.4f%% |      %3.4f%% | %12d | %12d | %12d | %12d |\n", hit_rate_lru, instr_hit_rate_lru, data_hit_rate_lru, instr_access_lru, instr_hit_lru, data_access_lru, data_hit_lru);
    printf("| bpLRU       | %3.4f%% |       %3.4f%% |      %3.4f%% | %12d | %12d | %12d | %12d |\n", hit_rate_bplru, instr_hit_rate_bplru, data_hit_rate_bplru, instr_access_bplru, instr_hit_bplru, data_access_bplru, data_hit_bplru);

    printf("| replacement | hit_rate | instr_hit_rate | data_hit_rate | instr_access |  instr_hit   | data_access  |   data_hit   |\n"
           "| :---------- | :------: | -------------: | ------------: | -----------: | -----------: | -----------: | -----------: |\n"
           "| LRU         | %3.4f%% |       %3.4f%% |      %3.4f%% | %12d | %12d | %12d | %12d |\n"
           "| bpLRU       | %3.4f%% |       %3.4f%% |      %3.4f%% | %12d | %12d | %12d | %12d |\n",
        hit_rate_lru, instr_hit_rate_lru, data_hit_rate_lru, instr_access_lru, instr_hit_lru, data_access_lru, data_hit_lru,
        hit_rate_bplru, instr_hit_rate_bplru, data_hit_rate_bplru, instr_access_bplru, instr_hit_bplru, data_access_bplru, data_hit_bplru
    );
    if(output_special) {
        save_results(out_file, out_addr, out_size, emul_lru);
    }
}