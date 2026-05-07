/*
 * log_shared.h
 *
 *  Created on: 2026/4/2
 *      Author: CPS
 */

#ifndef LOG_SHARED_H_
#define LOG_SHARED_H_

#include "ucos_ii.h"

#define LOG_SIZE 500

typedef enum {
	LOG_EVENT_SWITCH,
	LOG_EVENT_MISS,
	LOG_EVENT_LOCK,
} LOG_TYPE;

struct log_entry {
    INT32U timestamp;
    char info[32];
    char lock_name[32];
    int from;
    LOG_TYPE type;
    int to;
};

extern volatile INT8U stop_all_tasks;
extern volatile struct log_entry log_buf[LOG_SIZE];
extern volatile INT16U log_write_idx;
extern volatile INT16U log_read_idx;

#endif /* LOG_SHARED_H_ */
