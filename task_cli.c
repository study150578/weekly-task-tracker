#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 32
#define TITLE_MAX 100
#define SAVE_FILE "week_state.bin"

typedef struct {
    int id;
    char title[TITLE_MAX];
    int target_units;
    int done_units;
} Task;

typedef struct {
    Task total_task[MAX_TASKS];
    int task_count;
    int next_id;
} WeekStat;

/*
 * TODO 1: load_state
 * - Open `path` in binary read mode ("rb").
 * - If `fp` is NULL (first run), set task_count = 0 and next_id = 1, then return 1.
 * - Read 1 WeekStat block using fread(), close `fp`.
 * - Validate read_n == 1 and sane task_count / next_id values; if bad, reset and return 0.
 * - Otherwise return 1.
 */
static int load_state(const char *path, WeekStat *w) {
    (void)path;
    (void)w;

    FILE *fp = fopen(path,"rb");
    if(!fp)
    {
        w->task_count = 0;
        w->next_id = 1;
        fclose(fp);
        return 1;
    }

    size_t read_n = fread(w,sizeof(WeekStat),1,fp);
    if(read_n!=1 || w->task_count<0 || w->task_count > MAX_TASKS || w->next_id<1)
    {
        w->next_id =1;
        w->task_count = 0;
        fclose(fp);
        return 0;
    }
    fclose(fp); 
    return 1;
}

/*
 * TODO 2: save_state
 * - Open `path` in binary write mode ("wb").
 * - If `fp` is NULL, return 0.
 * - Write 1 WeekStat block using fwrite(), close `fp`.
 * - Return 1 if 1 block was written, else 0.
 */
static int save_state(const char *path, const WeekStat *w) {
    (void)path;
    (void)w;
    FILE *fp = fopen(path,"wb");

    if(!fp)
    {
        return 0;
    }
    size_t write_n = fwrite(w,sizeof(WeekStat),1,fp);
    fclose(fp);
    return write_n==1;
}

/*
 * TODO 3: add_task
 * - Reject if w->task_count >= MAX_TASKS or target_units <= 0 (return -1).
 * - Grab slot at index w->task_count, then increment w->task_count.
 * - Assign id from w->next_id++ and copy `title` safely with snprintf into TITLE_MAX.
 * - Set done_units = 0 and target_units = target_units.
 * - Return the new task's id.
 */
static int add_task(WeekStat *w, const char *title, int target_units) {
    (void)w;
    (void)title;
    (void)target_units;
    if(w->task_count >= MAX_TASKS||target_units<=0)
    {
        return -1;
    }

    Task *t = &w->total_task[w->task_count++];
    t->id = w->next_id++;
    snprintf(t->title,TITLE_MAX,"%s",title);
    t->done_units = 0;
    t->target_units = target_units;

    return t->id;   
}

/*
 * TODO 4: inc_task
 * - Reject if step <= 0 (return 0).
 * - Loop i from 0 to w->task_count - 1 to find matching `id`.
 * - Add `step` to done_units, and clamp so done_units never exceeds target_units.
 * - Return 1 on update, or 0 if no task had that `id`.
 */
static int inc_task(WeekStat *w, int id, int step) {
    (void)w;
    (void)id;
    (void)step;
    if(step <=0)
    {
        return 0;
    }
    for(int i=0;i<w->task_count-1;i++)
    {
        if(w->total_task[i].id==id)
        {
            w->total_task[i].done_units += step;
            if(w->total_task[i].done_units > w->total_task[i].target_units)
            {
                w->total_task[i].done_units = w->total_task[i].target_units;
            }
            return 1;
        }
    }
    return 0;
}

/*
 * TODO 5: mark_task_complete
 * - Loop i from 0 to w->task_count - 1 to find matching `id`.
 * - Set done_units = target_units and return 1.
 * - Return 0 if not found.
 */
static int mark_task_complete(WeekStat *w, int id) {
    (void)w;
    (void)id;
    //return 0;
    for(int i=0;i<w->task_count;i++)
    {
        if(w->total_task[i].id ==id)
        {
            w->total_task[i].done_units = w->total_task[i].target_units;
            return 1;
        }
    }
    return 0;
}

/*
 * TODO 6: calc_progress_percent
 * - If w->task_count == 0, return 0.0f (avoid division by zero).
 * - Count how many tasks have done_units >= target_units.
 * - Cast counts to float before dividing, multiply by 100.0f, and return.
 */
static float calc_progress_percent(const WeekStat *w) {
    (void)w;

    if(w->task_count==0)
    {
        return 0.0f;
    }
    int n=0;
    for(int i=0;i<w->task_count;i++)
    {
        if(w->total_task[i].done_units>=w->total_task[i].target_units)
        {
            n++;
        }
    }
    return ((float)n / (float)w->task_count) * 100.0f;
}

/*
 * TODO 7: print_list
 * - Print overall progress using calc_progress_percent(w).
 * - Loop through w->total_task[0 .. task_count - 1] and print [x] or [ ],
 *   task id, title, and done_units/target_units.
 */
static void print_list(const WeekStat *w) {
    (void)w;
    printf("Progress: %.1f%%\n",calc_progress_percent(w));
    for(int i=0;i<w->task_count;i++)
    {
        const Task *t = &w->total_task[i];
        int done = (t->done_units >= t->target_units);
        printf("[%c] #%d %s (%d/%d)\n",
        done? 'x':' ',
        t->id,
        t->title,
        t->done_units,
        t->target_units);
    }

}

/*
 * TODO 8: main
 * - Zero-initialize a WeekStat and call load_state(SAVE_FILE, &week).
 * - Handle CLI commands in argv[1]:
 *     "ls" (or argc < 2) -> print_list(&week)
 *     "add"              -> parse title (argv[2]) and optional units (argv[3], default 1),
 *                           call add_task, save_state if id >= 0
 *     "inc"              -> parse id (argv[2]) and optional step (argv[3], default 1),
 *                           call inc_task, save_state, print_list
 *     "done"             -> parse id (argv[2]), call mark_task_complete, save_state, print_list
 * - Print usage message and return 1 for unknown/missing arguments.
 */
int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    WeekStat week = {0};
    load_state(SAVE_FILE,&week);

    if(argc<2 || strcmp(argv[1],"ls")==0)
    {
        print_list(&week);
        return 0;
    }

    if(strcmp(argv[1],"add")==0&&argc>=3)
    {
        int target = (argc>=4) ? atoi(argv[3]):1;
        int id = add_task(&week, argv[2], target);
        if(id<0 || !save_state(SAVE_FILE,&week))
        {
            fprintf(stderr,"Failed to add/save task\n");
            return 1;
        }
        printf("Added #%d (%d units): %s\n",id,target,argv[2]);
        return 0;
    }

    if (strcmp(argv[1], "inc") == 0 && argc >= 3) {
        int id = atoi(argv[2]);
        int step = (argc >= 4) ? atoi(argv[3]) : 1;
        if (!inc_task(&week, id, step) || !save_state(SAVE_FILE, &week)) {
            fprintf(stderr, "Task #%d not found or save failed\n", id);
            return 1;
        }
        print_list(&week);
        return 0;
    }

    if (strcmp(argv[1], "done") == 0 && argc >= 3) {
        int id = atoi(argv[2]);
        if (!mark_task_complete(&week, id) || !save_state(SAVE_FILE, &week)) {
            fprintf(stderr, "Task #%d not found or save failed\n", id);
            return 1;
        }
        print_list(&week);
        return 0;
    }
    printf("Usage: wtkr ls | add \"title\" [units] | inc <id> [step] | done <id>\n");

    return 0;
}