#ifndef HEARTBEAT_DISPATCH_H
#define HEARTBEAT_DISPATCH_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HEARTBEAT_DISPATCH_MAX_TICK_MS UINT16_MAX

typedef void (*heartbeat_module_init_fn_t)(void);
typedef void (*heartbeat_module_tick_fn_t)(uint16_t tick_ms);
typedef bool (*heartbeat_module_task_fn_t)(void);
typedef bool (*heartbeat_module_busy_fn_t)(void);

typedef struct
{
    const char *name;
    heartbeat_module_init_fn_t init;
    heartbeat_module_tick_fn_t tick;
    heartbeat_module_task_fn_t task;
    heartbeat_module_busy_fn_t is_busy;
} heartbeat_module_t;

typedef void (*heartbeat_enter_critical_fn_t)(void);
typedef void (*heartbeat_exit_critical_fn_t)(void);

typedef struct
{
    heartbeat_enter_critical_fn_t enter_critical;
    heartbeat_exit_critical_fn_t exit_critical;
} heartbeat_dispatch_port_t;

void heartbeat_dispatch_init(const heartbeat_dispatch_port_t *port,
                             const heartbeat_module_t *modules,
                             uint8_t module_count);
void heartbeat_dispatch_init_modules(void);

void heartbeat_dispatch_isr_on_tick(uint16_t tick_ms);
bool heartbeat_dispatch_has_pending_tick(void);
uint16_t heartbeat_dispatch_process_tick(void);
void heartbeat_dispatch_process_tasks(void);
bool heartbeat_dispatch_is_any_busy(void);

#ifdef __cplusplus
}
#endif

#endif
