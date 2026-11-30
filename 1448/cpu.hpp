# ifndef _SJTU_CPP_FINAL_CPU_HPP_
# define _SJTU_CPP_FINAL_CPU_HPP_

#include <utility>
# include <vector>
# include "task.hpp"

using namespace std;

typedef unsigned int uint;

namespace sjtu {
    // CPU base class, modifications is not allowed.
    class CPU {
    protected:
        CPUState state;
        vector<Task> tasks;

    public:
        CPU() : tasks() {
            state = idle;
        }

        // Add a new task.
        int addTask(const Task &t) {
            tasks.push_back(t);
            return 1;
        }

        // Change the priority of one process, return 1 if success and return 0 if fail.
        int changePriority(uint task_id, uint priority) {
            for (auto &task: tasks)
                if (task.task_id == task_id) {
                    task.priority = priority;
                    return 1;
                }
            return 0;
        }

        virtual pair<CPUState, uint> run() = 0;

        void execute(std::vector<Task>::iterator it){
            it->time--;
            if (it->time == 0) tasks.erase(it);
            if (tasks.empty()) state = idle;
        }

        virtual ~ CPU() = default;
    };

    // FCFS method based CPU.
    class CPU_FCFS : public CPU {
        pair<CPUState, uint> run()override{
            if (tasks.empty()) {
                state=idle;
                return make_pair(idle, 0);
            }
            state=busy;
            int curid=tasks[0].task_id;
            execute(tasks.begin());
            return make_pair(busy, curid);
        }
    };

    // SRTF method based CPU.
    class CPU_SRTF : public CPU {
        pair<CPUState, uint> run()override{
            if (tasks.empty()) {
                state=idle;
                return make_pair(idle, 0);
            }
            state=busy;
            auto st = tasks.begin();
            int min_time = st->time;
            for(auto it=tasks.begin();it!=tasks.end();it++){
                if (it->time < min_time){
                    min_time = it->time;
                    st = it;
                }
            }
            int curid = st->task_id;
            execute(st);
            return make_pair(busy, curid);
        }

    };

    // priority method based CPU.
    class CPU_PRIORITY : public CPU {
        pair<CPUState, uint> run()override{
            if (tasks.empty()) {
                state=idle;
                return make_pair(idle, 0);
            }
            state=busy;
            auto st = tasks.begin();
            int min_pri = st->priority;
            for(auto it=tasks.begin();it!=tasks.end();it++){
                if (it->priority < min_pri){
                    min_pri = it->priority;
                    st = it;
                }
            }
            int curid = st->task_id;
            execute(st);
            return make_pair(busy, curid);
        }
    };
}

# endif