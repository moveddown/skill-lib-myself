#ifndef MODULE_TICK_TASK_H
#define MODULE_TICK_TASK_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void module_tick_task_init(void);
void module_tick_task_reset(void);

void module_tick_task_set_event(void);
void module_tick_task_irq_handler(void);

void module_tick_task_tick(uint16_t tick_ms);
bool module_tick_task_task(void);
bool module_tick_task_is_busy(void);

#ifdef __cplusplus
}
#endif

#endif
