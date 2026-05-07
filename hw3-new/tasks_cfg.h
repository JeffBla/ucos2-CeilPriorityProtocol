/*
 * tasks_cfg.h
 *
 *  Created on: 2026/5/7
 *      Author: CPS
 */

#ifndef TASKS_CFG_H_
#define TASKS_CFG_H_

typedef enum {
    ACT_RUN,
    ACT_LOCK,
    ACT_UNLOCK,
    ACT_END
} ACTION_TYPE;

typedef struct {
    ACTION_TYPE type;
    INT8U lock_id;
    INT32U ticks;
} TASK_ACTION;

typedef struct {
    INT8U task_id;
    INT8U prio;
    INT32U arrival;
    TASK_ACTION *actions;
} TASK_CFG;

TASK_ACTION T1_S1[] = {
	{ACT_RUN,    0, 2},
	{ACT_LOCK,   0, 0},  /* lock R1 */
	{ACT_RUN,    0, 2},
	{ACT_LOCK,   1, 0},  /* lock R2 */
	{ACT_RUN,    0, 2},
	{ACT_UNLOCK, 1, 0},  /* unlock R2 */
	{ACT_UNLOCK, 0, 0},  /* unlock R1 */
	{ACT_END,    0, 0}
};

TASK_ACTION T2_S1[] = {
	{ACT_RUN,    0, 2},
	{ACT_LOCK,   1, 0},  /* lock R2 */
	{ACT_RUN,    0, 4},
	{ACT_UNLOCK, 1, 0},
	{ACT_END,    0, 0}
};

TASK_ACTION T3_S1[] = {
	{ACT_RUN,    0, 2},
	{ACT_LOCK,   0, 0},  /* lock R1 */
	{ACT_RUN,    0, 7},
	{ACT_UNLOCK, 0, 0},
	{ACT_END,    0, 0}
};

TASK_ACTION T1_S2[] = {
    {ACT_RUN,    0, 2},
    {ACT_LOCK,   1, 0},  /* lock R2 */
    {ACT_RUN,    0, 3},
    {ACT_LOCK,   0, 0},  /* lock R1 */
    {ACT_RUN,    0, 3},
    {ACT_UNLOCK, 0, 0},
    {ACT_RUN,    0, 3},
    {ACT_UNLOCK, 1, 0},
    {ACT_END,    0, 0}
};

TASK_ACTION T2_S2[] = {
    {ACT_RUN,    0, 2},
    {ACT_LOCK,   0, 0},  /* lock R1 */
    {ACT_RUN,    0, 6},
    {ACT_LOCK,   1, 0},  /* lock R2 */
    {ACT_RUN,    0, 2},
    {ACT_UNLOCK, 1, 0},
    {ACT_RUN,    0, 2},
    {ACT_UNLOCK, 0, 0},
    {ACT_END,    0, 0}
};

TASK_CFG Scenario1[3] = {
    {1, 3, 8, T1_S1},  /* H  */
    {2, 4, 4, T2_S1},  /* L1 */
    {3, 5, 0, T3_S1}   /* L2 */
};

TASK_CFG Scenario2[2] = {
    {1, 3, 5, T1_S2},  /* H */
    {2, 4, 0, T2_S2}   /* L */
};

#endif /* TASKS_CFG_H_ */
