/*
*********************************************************************************************************
*                                                uC/OS-II
*                                          The Real-Time Kernel
*
*                           (c) Copyright 1992-2002, Jean J. Labrosse, Weston, FL
*                                           All Rights Reserved
*
*                                               EXAMPLE #1
*********************************************************************************************************
*/

#include "includes.h"
#include "tasks_cfg.h"

#include <stdio.h>
#include <log_shared.h>
#include <string.h>


/*
*********************************************************************************************************
*                                               CONSTANTS
*********************************************************************************************************
*/

#define  TASK_STK_SIZE                 512       /* Size of each task's stacks (# of WORDs)            */
#define  N_TASKS                        3       /* Number of identical tasks                          */
#define N_LOCKS							2
#define TASKDISPPRIOR 					10
#define DISP_PERIOD						20

/*
*********************************************************************************************************
*                                               VARIABLES
*********************************************************************************************************
*/

OS_STK        TaskStk[N_TASKS][TASK_STK_SIZE];        /* Tasks stacks                                  */
OS_STK        TaskStartStk[TASK_STK_SIZE];
OS_STK        TaskDispStk[TASK_STK_SIZE];

int locks_prio[N_LOCKS] = {1, 2};
OS_EVENT *Locks[N_LOCKS];

/*
*********************************************************************************************************
*                                           FUNCTION PROTOTYPES
*********************************************************************************************************
*/

        void  Task(void *data);                       /* Function prototypes of tasks                  */
        void  TaskStart(void *data);                  /* Function prototypes of Startup task           */
static  void  TaskStartCreateTasks(TASK_CFG cfgs[]);
        void  TaskDisp(void *data);
        void  CreateLocks(void);


/*$PAGE*/
/*
*********************************************************************************************************
*                                                MAIN
*********************************************************************************************************
*/

int g_base_release_time;
int isFirstTask = 1;

int  main (void)
{
    OSInit();                                              /* Initialize uC/OS-II                      */
    OSTaskCreate(TaskStart, (void *)0, &TaskStartStk[TASK_STK_SIZE - 1], 0);
    OSStart();                                             /* Start multitasking                       */
    return 0;
}


/*
*********************************************************************************************************
*                                              STARTUP TASK
*********************************************************************************************************
*/

void CreateLocks(void)
{
	INT8U i;
    INT8U err;
    char name[32];

    for(i=0; i<N_LOCKS; i++){
    	Locks[i] = OSMutexCreate(locks_prio[i], &err);
    	snprintf(name, sizeof(name), "R%d", i+1);
    	OSEventNameSet(Locks[i], name, &err);
    }
}

void  TaskStart (void *pdata)
{
#if OS_CRITICAL_METHOD == 3
    OS_CPU_SR cpu_sr;
#endif

    pdata = pdata;                                         /* Prevent compiler warning                 */

    CreateLocks();

    /*<< Enter critical section to avoid preemption >>*/
    OS_ENTER_CRITICAL();
    /*<< Reset time to make all processes at the same start point >>*/
    OSTimeSet(0);
    TaskStartCreateTasks(Scenario1);                                /* Create all the application tasks         */
    OS_EXIT_CRITICAL();

    /*<< Make sure the start point still at the 0 >>*/
    OSTimeSet(0);
    OSTaskDel(OS_PRIO_SELF);                               /* Startup done: let worker tasks run       */
}

/*$PAGE*/
/*
*********************************************************************************************************
*                                             CREATE TASKS
*********************************************************************************************************
*/

static  void  TaskStartCreateTasks (TASK_CFG cfgs[])
{
#if OS_CRITICAL_METHOD == 3
    OS_CPU_SR cpu_sr;
#endif

    INT8U  i;
    INT8U  err;
    OS_TCB *ptcb;

    INT32U base_time;
    base_time = OSTimeGet();
    for (i = 0; i < N_TASKS; i++) {
	   err = OSTaskCreate(Task, (void *)&cfgs[i], &TaskStk[i][TASK_STK_SIZE - 1], cfgs[i].prio);
//	   if (err != OS_NO_ERR) {
//		   printf("\nCreate task prio %d failed err=%u", prio, (unsigned int)err);
//	   }

   }
   err = OSTaskCreate(TaskDisp, (void *)0, &TaskDispStk[TASK_STK_SIZE - 1], TASKDISPPRIOR);
//   if (err != OS_NO_ERR) {
//	   printf("\nCreate TaskDisp failed err=%u", (unsigned int)err);
//   }
}

/*
*********************************************************************************************************
*                                                  TASKS
*********************************************************************************************************
*/
void RunForTicks(INT32U ticks)
{
    INT32U start;

    start = OSTimeGet();

    while (OSTimeGet() - start < ticks) {
        /* busy wait */
    }
}

void Task(void *pdata)
{
    TASK_CFG *cfg;
    TASK_ACTION *act;
    INT8U err;
    INT8U i;

    cfg = (TASK_CFG *)pdata;

    OSTimeDly(cfg->arrival);

    i = 0;
    while (1) {
        act = &cfg->actions[i];

        switch (act->type) {
        case ACT_RUN:
            RunForTicks(act->ticks);
            break;

        case ACT_LOCK:
            OSMutexPend(Locks[act->lock_id], 0, &err);
            break;

        case ACT_UNLOCK:
            OSMutexPost(Locks[act->lock_id]);
            break;

        case ACT_END:
            OSTaskDel(OS_PRIO_SELF);
            break;
        }

        i++;
    }
}

void  TaskDisp (void *data)
{
#if OS_CRITICAL_METHOD == 3                                /* Allocate storage for CPU status register */
    OS_CPU_SR  cpu_sr;
#endif

    INT32U now, delay;

    struct log_entry entry;
    INT8U      hasEntry;

    data = data;

    while(1) {
    	while(1){
			hasEntry = 0;
			OS_ENTER_CRITICAL();
			if (log_write_idx != log_read_idx) {
				entry = log_buf[log_read_idx];
				log_read_idx = (log_read_idx + 1) % LOG_SIZE;
				hasEntry = 1;
			}
			OS_EXIT_CRITICAL();

			if (hasEntry) {
				if(entry.type == LOG_EVENT_MISS){
					printf("\ntime: %d, task%d exceed deadline",
						 (unsigned long)entry.timestamp,
						 (unsigned int)entry.from);
					OSTimeDly(5);
					return;
				} else if(entry.type == LOG_EVENT_LOCK){
					printf("\n%10lu %-10s %s (Prio=%u changes to=%u",
							(unsigned long)entry.timestamp,
							entry.info,
							entry.lock_name,
							(unsigned int)entry.from,
							(unsigned int)entry.to);
				}else {
					printf("\n%10lu %-10s %5u %5u",
							(unsigned long)entry.timestamp,
							entry.info,
							(unsigned int)entry.from,
							(unsigned int)entry.to);
				}
			}else{
				break;
			}
    	}
    }
}
