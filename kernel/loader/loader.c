#include <os/task.h>
#include <os/string.h>
#include <os/kernel.h>
#include <type.h>
#include <task_addr.h>
#define TASK_ENTRY_START 0x52000000

#define TASK_OFFSET_BETWEEN 0x10000

#define TASK_BLOCK_SIZE_FIRM 15
uint64_t load_task_img(int taskid)
{
    /**
     * TODO:
     * 1. [p1-task3] load task from image via task id, and return its entrypoint
     * 2. [p1-task4] load task via task name, thus the arg should be 'char *taskname'
     */
    
    extern task_info_t tasks[TASK_MAXNUM];
    if (taskid < TASK_MAXNUM ){   // ??
  
        
        // unsigned int task_entry =  0x52000000;

        // unsigned int task_offset_between = 0x10000;

        unsigned int task_entry_target = TASK_ENTRY_START + taskid* TASK_OFFSET_BETWEEN;
        unsigned int block_id =  1 + TASK_BLOCK_SIZE_FIRM + TASK_BLOCK_SIZE_FIRM * taskid;
        
        bios_sd_read(task_entry_target, TASK_BLOCK_SIZE_FIRM , block_id);
        return task_entry_target;
        
    }
    else {
        return  0;
    }

}