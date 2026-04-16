#include "module_tick_task.h"

#include <string.h>

#define MODULE_TICK_TASK_FILTER_MS 20U
#define MODULE_TICK_TASK_HOLD_MS   100U

typedef enum
{
    MODULE_TICK_TASK_STATE_IDLE = 0,
    MODULE_TICK_TASK_STATE_ACTIVE,
} module_tick_task_state_t;

typedef struct
{
    module_tick_task_state_t state;
    bool pending_event;
    bool busy;
    uint16_t filter_ms;
    uint16_t hold_ms;
} module_tick_task_ctx_t;

static module_tick_task_ctx_t g_module_tick_task;

static uint16_t module_tick_task_sub_ms(uint16_t value, uint16_t tick_ms)
{
    return (value > tick_ms) ? (value - tick_ms) : 0U;
}

void module_tick_task_init(void)
{
    module_tick_task_reset();
}

void module_tick_task_reset(void)
{
    memset(&g_module_tick_task, 0, sizeof(g_module_tick_task));
}

void module_tick_task_set_event(void)
{
    g_module_tick_task.pending_event = true;
    g_module_tick_task.filter_ms = MODULE_TICK_TASK_FILTER_MS;
    g_module_tick_task.busy = true;
}

void module_tick_task_irq_handler(void)
{
    g_module_tick_task.pending_event = true;
}

void module_tick_task_tick(uint16_t tick_ms)
{
    if (tick_ms == 0U)
        return;

    g_module_tick_task.filter_ms =
        module_tick_task_sub_ms(g_module_tick_task.filter_ms, tick_ms);
    g_module_tick_task.hold_ms =
        module_tick_task_sub_ms(g_module_tick_task.hold_ms, tick_ms);
}

bool module_tick_task_task(void)
{
    switch (g_module_tick_task.state)
    {
    case MODULE_TICK_TASK_STATE_IDLE:
        if (g_module_tick_task.pending_event &&
            (g_module_tick_task.filter_ms == 0U))
        {
            g_module_tick_task.pending_event = false;
            g_module_tick_task.state = MODULE_TICK_TASK_STATE_ACTIVE;
            g_module_tick_task.hold_ms = MODULE_TICK_TASK_HOLD_MS;
            g_module_tick_task.busy = true;
            return true;
        }
        break;

    case MODULE_TICK_TASK_STATE_ACTIVE:
        if (g_module_tick_task.hold_ms == 0U)
        {
            g_module_tick_task.state = MODULE_TICK_TASK_STATE_IDLE;
            g_module_tick_task.busy = false;
            return true;
        }
        break;

    default:
        g_module_tick_task.state = MODULE_TICK_TASK_STATE_IDLE;
        g_module_tick_task.busy = false;
        break;
    }

    return g_module_tick_task.busy;
}

bool module_tick_task_is_busy(void)
{
    return g_module_tick_task.busy;
}
