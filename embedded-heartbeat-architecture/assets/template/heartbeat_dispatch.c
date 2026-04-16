#include "heartbeat_dispatch.h"

#include <string.h>

typedef struct
{
    heartbeat_dispatch_port_t port;
    const heartbeat_module_t *modules;
    uint8_t module_count;
    volatile uint16_t pending_tick_ms;
    bool initialized;
} heartbeat_dispatch_ctx_t;

static heartbeat_dispatch_ctx_t g_heartbeat_dispatch;

static void heartbeat_dispatch_enter_critical(void)
{
    if (g_heartbeat_dispatch.port.enter_critical != NULL)
        g_heartbeat_dispatch.port.enter_critical();
}

static void heartbeat_dispatch_exit_critical(void)
{
    if (g_heartbeat_dispatch.port.exit_critical != NULL)
        g_heartbeat_dispatch.port.exit_critical();
}

static void heartbeat_dispatch_add_tick(uint16_t tick_ms)
{
    uint32_t total;

    total = (uint32_t)g_heartbeat_dispatch.pending_tick_ms + tick_ms;
    if (total > HEARTBEAT_DISPATCH_MAX_TICK_MS)
        total = HEARTBEAT_DISPATCH_MAX_TICK_MS;

    g_heartbeat_dispatch.pending_tick_ms = (uint16_t)total;
}

void heartbeat_dispatch_init(const heartbeat_dispatch_port_t *port,
                             const heartbeat_module_t *modules,
                             uint8_t module_count)
{
    memset(&g_heartbeat_dispatch, 0, sizeof(g_heartbeat_dispatch));

    if ((modules == NULL) || (module_count == 0U))
        return;

    if (port != NULL)
        g_heartbeat_dispatch.port = *port;

    g_heartbeat_dispatch.modules = modules;
    g_heartbeat_dispatch.module_count = module_count;
    g_heartbeat_dispatch.initialized = true;
}

void heartbeat_dispatch_init_modules(void)
{
    uint8_t index;

    if (g_heartbeat_dispatch.initialized == false)
        return;

    for (index = 0U; index < g_heartbeat_dispatch.module_count; index++)
    {
        if (g_heartbeat_dispatch.modules[index].init != NULL)
            g_heartbeat_dispatch.modules[index].init();
    }
}

void heartbeat_dispatch_isr_on_tick(uint16_t tick_ms)
{
    if ((g_heartbeat_dispatch.initialized == false) || (tick_ms == 0U))
        return;

    heartbeat_dispatch_enter_critical();
    heartbeat_dispatch_add_tick(tick_ms);
    heartbeat_dispatch_exit_critical();
}

bool heartbeat_dispatch_has_pending_tick(void)
{
    bool has_pending;

    if (g_heartbeat_dispatch.initialized == false)
        return false;

    heartbeat_dispatch_enter_critical();
    has_pending = (g_heartbeat_dispatch.pending_tick_ms != 0U);
    heartbeat_dispatch_exit_critical();

    return has_pending;
}

uint16_t heartbeat_dispatch_process_tick(void)
{
    uint8_t index;
    uint16_t tick_ms;

    if (g_heartbeat_dispatch.initialized == false)
        return 0U;

    heartbeat_dispatch_enter_critical();
    tick_ms = g_heartbeat_dispatch.pending_tick_ms;
    g_heartbeat_dispatch.pending_tick_ms = 0U;
    heartbeat_dispatch_exit_critical();

    if (tick_ms == 0U)
        return 0U;

    for (index = 0U; index < g_heartbeat_dispatch.module_count; index++)
    {
        if (g_heartbeat_dispatch.modules[index].tick != NULL)
            g_heartbeat_dispatch.modules[index].tick(tick_ms);
    }

    return tick_ms;
}

void heartbeat_dispatch_process_tasks(void)
{
    uint8_t index;

    if (g_heartbeat_dispatch.initialized == false)
        return;

    for (index = 0U; index < g_heartbeat_dispatch.module_count; index++)
    {
        if (g_heartbeat_dispatch.modules[index].task != NULL)
            g_heartbeat_dispatch.modules[index].task();
    }
}

bool heartbeat_dispatch_is_any_busy(void)
{
    uint8_t index;

    if (g_heartbeat_dispatch.initialized == false)
        return false;

    for (index = 0U; index < g_heartbeat_dispatch.module_count; index++)
    {
        if ((g_heartbeat_dispatch.modules[index].is_busy != NULL) &&
            g_heartbeat_dispatch.modules[index].is_busy())
        {
            return true;
        }
    }

    return false;
}
