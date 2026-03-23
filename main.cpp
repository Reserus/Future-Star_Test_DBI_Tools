#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

struct Block {
    long long start = 0;
    long long size = 0;
    long long accesses = 0;
    int create_event = 0;
    bool alive = true;
};

int main() {
    
    std::vector<Block> blocks;
    std::map<long long, int> active;

    std::string cmd;
    int event_id = 0;

    while (std::cin >> cmd) {
        ++event_id;

        if (cmd == "malloc") {
            long long ptr, size;
            std::cin >> ptr >> size;

            Block b;
            b.start = ptr;
            b.size = size;
            b.accesses = 0;
            b.create_event = event_id;
            b.alive = true;

            blocks.push_back(b);
            active[ptr] = static_cast<int>(blocks.size()) - 1;
        }
        else if (cmd == "free") {
            long long ptr;
            std::cin >> ptr;

            auto it = active.find(ptr);
            if (it != active.end()) {
                int id = it->second;
                blocks[id].alive = false;
                active.erase(it);
            }
        }
        else if (cmd == "realloc") {
            long long old_ptr, new_ptr, new_size;
            std::cin >> old_ptr >> new_ptr >> new_size;

            if (old_ptr == 0) {
                Block b;
                b.start = new_ptr;
                b.size = new_size;
                b.accesses = 0;
                b.create_event = event_id;
                b.alive = true;

                blocks.push_back(b);
                active[new_ptr] = static_cast<int>(blocks.size()) - 1;
            } else {
                auto it = active.find(old_ptr);
                if (it != active.end()) {
                    int id = it->second;
                    active.erase(it);

                    blocks[id].start = new_ptr;
                    blocks[id].size = new_size;

                    active[new_ptr] = id;
                }
            }
        }
        else if (cmd == "access") {
            long long ptr;
            std::cin >> ptr;

            auto it = active.upper_bound(ptr);

            if (it != active.begin()) {
                --it;

                int id = it->second;
                long long start = blocks[id].start;
                long long size = blocks[id].size;

                if (blocks[id].alive && start <= ptr && ptr < start + size) {
                    ++blocks[id].accesses;
                }
            }
        }
        else if (cmd == "get") {
            int k;
            std::cin >> k;

            std::vector<int> ids;
            ids.reserve(blocks.size());

            for (int i = 0; i < static_cast<int>(blocks.size()); ++i) {
                ids.push_back(i);
            }

            std::sort(ids.begin(), ids.end(), [&](int a, int b) {
                if (blocks[a].accesses != blocks[b].accesses) {
                    return blocks[a].accesses > blocks[b].accesses;
                }
                return blocks[a].create_event < blocks[b].create_event;
            });

            for (int i = 0; i < k; ++i) {
                if (i > 0) std::cout << ' ';
                std::cout << blocks[ids[i]].create_event;
            }
            std::cout << '\n';
        }
    }

    return 0;
}