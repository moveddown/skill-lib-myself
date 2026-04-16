#include "led_ctrl.h"

#include <string.h>

#define LED_CTRL_INVALID_ID 0xFFU
#define LED_CTRL_DEFAULT_MS 100U

typedef struct
{
    bool active;
    uint8_t priority;
    led_ctrl_main_mode_t mode;
    led_ctrl_pattern_t pattern;
} led_ctrl_main_request_t;

typedef struct
{
    bool active;
    led_ctrl_aux_mode_t mode;
    led_ctrl_pattern_t pattern;
} led_ctrl_aux_request_t;

typedef struct
{
    bool active;
    uint8_t source_id;
    led_ctrl_main_mode_t mode;
    led_ctrl_pattern_t pattern;
    bool phase_on;
    uint16_t timer_ms;
    uint8_t pulse_count;
} led_ctrl_main_runtime_t;

typedef struct
{
    bool active;
    led_ctrl_aux_mode_t mode;
    led_ctrl_pattern_t pattern;
    bool phase_on;
    uint16_t timer_ms;
    uint8_t pulse_count;
} led_ctrl_aux_runtime_t;

typedef struct
{
    led_ctrl_port_t port;
    bool initialized;
    bool sleep_active;
    bool force_apply;
    bool busy;

    led_ctrl_main_request_t main_req[LED_CTRL_MAIN_SOURCE_COUNT];
    led_ctrl_aux_request_t aux_req[LED_CTRL_AUX_COUNT];
    bool status_req[LED_CTRL_STATUS_COUNT];

    led_ctrl_main_runtime_t main_rt;
    led_ctrl_aux_runtime_t aux_rt[LED_CTRL_AUX_COUNT];

    bool out_main[LED_CTRL_MAIN_CHANNEL_COUNT];
    bool out_aux[LED_CTRL_AUX_COUNT];
    bool out_status[LED_CTRL_STATUS_COUNT];
} led_ctrl_ctx_t;

static led_ctrl_ctx_t g_led_ctrl;

static uint16_t led_ctrl_norm_ms(uint16_t value)
{
    return (value == 0U) ? LED_CTRL_DEFAULT_MS : value;
}

static bool led_ctrl_pattern_equal(const led_ctrl_pattern_t *left, const led_ctrl_pattern_t *right)
{
    return (left->on_ms == right->on_ms) &&
           (left->off_ms == right->off_ms) &&
           (left->hold_ms == right->hold_ms) &&
           (left->pulse_count == right->pulse_count) &&
           (left->start_on == right->start_on);
}

static bool led_ctrl_pattern_is_continuous(const led_ctrl_pattern_t *pattern)
{
    return (pattern->pulse_count == LED_CTRL_PULSE_CONTINUOUS);
}

static bool led_ctrl_main_mode_is_blink(led_ctrl_main_mode_t mode)
{
    return (mode == LED_CTRL_MAIN_MODE_RED_BLINK) ||
           (mode == LED_CTRL_MAIN_MODE_GREEN_BLINK) ||
           (mode == LED_CTRL_MAIN_MODE_BOTH_BLINK) ||
           (mode == LED_CTRL_MAIN_MODE_RG_TOGGLE);
}

static bool led_ctrl_aux_mode_is_blink(led_ctrl_aux_mode_t mode)
{
    return (mode == LED_CTRL_AUX_MODE_BLINK);
}

static void led_ctrl_apply_output(bool desired,
                                  bool *current,
                                  uint8_t id,
                                  led_ctrl_write_fn_t write_fn,
                                  led_ctrl_hook_fn_t prepare_fn,
                                  led_ctrl_hook_fn_t release_fn)
{
    if ((!g_led_ctrl.force_apply) && (*current == desired))
        return;

    if (desired)
    {
        if (g_led_ctrl.sleep_active && (prepare_fn != NULL))
            prepare_fn(id);
        if (write_fn != NULL)
            write_fn(id, true);
    }
    else
    {
        if (write_fn != NULL)
            write_fn(id, false);
        if (g_led_ctrl.sleep_active && (release_fn != NULL))
            release_fn(id);
    }

    *current = desired;
}

static void led_ctrl_main_calc_outputs(bool *red_on, bool *green_on)
{
    *red_on = false;
    *green_on = false;

    switch (g_led_ctrl.main_rt.mode)
    {
    case LED_CTRL_MAIN_MODE_RED_ON:
        *red_on = true;
        break;

    case LED_CTRL_MAIN_MODE_GREEN_ON:
        *green_on = true;
        break;

    case LED_CTRL_MAIN_MODE_BOTH_ON:
        *red_on = true;
        *green_on = true;
        break;

    case LED_CTRL_MAIN_MODE_RED_BLINK:
        *red_on = g_led_ctrl.main_rt.phase_on;
        break;

    case LED_CTRL_MAIN_MODE_GREEN_BLINK:
        *green_on = g_led_ctrl.main_rt.phase_on;
        break;

    case LED_CTRL_MAIN_MODE_BOTH_BLINK:
        *red_on = g_led_ctrl.main_rt.phase_on;
        *green_on = g_led_ctrl.main_rt.phase_on;
        break;

    case LED_CTRL_MAIN_MODE_RG_TOGGLE:
        if (g_led_ctrl.main_rt.phase_on)
            *red_on = true;
        else
            *green_on = true;
        break;

    case LED_CTRL_MAIN_MODE_OFF:
    default:
        break;
    }
}

static bool led_ctrl_aux_calc_output(uint8_t aux_id)
{
    const led_ctrl_aux_runtime_t *runtime = &g_led_ctrl.aux_rt[aux_id];

    switch (runtime->mode)
    {
    case LED_CTRL_AUX_MODE_ON:
        return true;

    case LED_CTRL_AUX_MODE_BLINK:
        return runtime->phase_on;

    case LED_CTRL_AUX_MODE_OFF:
    default:
        return false;
    }
}

static void led_ctrl_main_enter_off(void)
{
    memset(&g_led_ctrl.main_rt, 0, sizeof(g_led_ctrl.main_rt));
    g_led_ctrl.main_rt.source_id = LED_CTRL_INVALID_ID;
    g_led_ctrl.main_rt.mode = LED_CTRL_MAIN_MODE_OFF;
}

static void led_ctrl_main_enter(uint8_t source_id, const led_ctrl_main_request_t *request)
{
    g_led_ctrl.main_rt.active = false;
    g_led_ctrl.main_rt.source_id = source_id;
    g_led_ctrl.main_rt.mode = request->mode;
    g_led_ctrl.main_rt.pattern = request->pattern;
    g_led_ctrl.main_rt.phase_on = request->pattern.start_on;
    g_led_ctrl.main_rt.timer_ms = 0U;
    g_led_ctrl.main_rt.pulse_count = request->pattern.pulse_count;

    if (led_ctrl_main_mode_is_blink(request->mode))
    {
        g_led_ctrl.main_rt.active = true;
        g_led_ctrl.main_rt.phase_on = request->pattern.start_on;
        g_led_ctrl.main_rt.timer_ms = g_led_ctrl.main_rt.phase_on ?
                                      led_ctrl_norm_ms(request->pattern.on_ms) :
                                      led_ctrl_norm_ms(request->pattern.off_ms);
    }
    else if (request->pattern.hold_ms != 0U)
    {
        g_led_ctrl.main_rt.active = true;
        g_led_ctrl.main_rt.timer_ms = request->pattern.hold_ms;
    }
}

static void led_ctrl_aux_enter_off(uint8_t aux_id)
{
    memset(&g_led_ctrl.aux_rt[aux_id], 0, sizeof(g_led_ctrl.aux_rt[aux_id]));
    g_led_ctrl.aux_rt[aux_id].mode = LED_CTRL_AUX_MODE_OFF;
}

static void led_ctrl_aux_enter(uint8_t aux_id, const led_ctrl_aux_request_t *request)
{
    led_ctrl_aux_runtime_t *runtime = &g_led_ctrl.aux_rt[aux_id];

    runtime->active = false;
    runtime->mode = request->mode;
    runtime->pattern = request->pattern;
    runtime->phase_on = request->pattern.start_on;
    runtime->timer_ms = 0U;
    runtime->pulse_count = request->pattern.pulse_count;

    if (led_ctrl_aux_mode_is_blink(request->mode))
    {
        runtime->active = true;
        runtime->phase_on = request->pattern.start_on;
        runtime->timer_ms = runtime->phase_on ?
                            led_ctrl_norm_ms(request->pattern.on_ms) :
                            led_ctrl_norm_ms(request->pattern.off_ms);
    }
    else if (request->pattern.hold_ms != 0U)
    {
        runtime->active = true;
        runtime->timer_ms = request->pattern.hold_ms;
    }
}

static void led_ctrl_main_process_timeout(void)
{
    bool continuous;

    if (g_led_ctrl.main_rt.active == false)
        return;

    if (led_ctrl_main_mode_is_blink(g_led_ctrl.main_rt.mode))
    {
        continuous = led_ctrl_pattern_is_continuous(&g_led_ctrl.main_rt.pattern);

        if (g_led_ctrl.main_rt.timer_ms != 0U)
            return;

        if (g_led_ctrl.main_rt.phase_on)
        {
            g_led_ctrl.main_rt.phase_on = false;
            g_led_ctrl.main_rt.timer_ms = led_ctrl_norm_ms(g_led_ctrl.main_rt.pattern.off_ms);

            if ((!continuous) && (g_led_ctrl.main_rt.pulse_count > 0U))
                g_led_ctrl.main_rt.pulse_count--;
        }
        else if ((!continuous) && (g_led_ctrl.main_rt.pulse_count == 0U))
        {
            if (g_led_ctrl.main_rt.source_id < LED_CTRL_MAIN_SOURCE_COUNT)
                g_led_ctrl.main_req[g_led_ctrl.main_rt.source_id].active = false;
        }
        else
        {
            g_led_ctrl.main_rt.phase_on = true;
            g_led_ctrl.main_rt.timer_ms = led_ctrl_norm_ms(g_led_ctrl.main_rt.pattern.on_ms);
        }

        return;
    }

    if ((g_led_ctrl.main_rt.timer_ms == 0U) && (g_led_ctrl.main_rt.pattern.hold_ms != 0U))
    {
        if (g_led_ctrl.main_rt.source_id < LED_CTRL_MAIN_SOURCE_COUNT)
            g_led_ctrl.main_req[g_led_ctrl.main_rt.source_id].active = false;
    }
}

static void led_ctrl_aux_process_timeout(uint8_t aux_id)
{
    led_ctrl_aux_runtime_t *runtime = &g_led_ctrl.aux_rt[aux_id];
    bool continuous;

    if (runtime->active == false)
        return;

    if (led_ctrl_aux_mode_is_blink(runtime->mode))
    {
        continuous = led_ctrl_pattern_is_continuous(&runtime->pattern);

        if (runtime->timer_ms != 0U)
            return;

        if (runtime->phase_on)
        {
            runtime->phase_on = false;
            runtime->timer_ms = led_ctrl_norm_ms(runtime->pattern.off_ms);

            if ((!continuous) && (runtime->pulse_count > 0U))
                runtime->pulse_count--;
        }
        else if ((!continuous) && (runtime->pulse_count == 0U))
        {
            g_led_ctrl.aux_req[aux_id].active = false;
        }
        else
        {
            runtime->phase_on = true;
            runtime->timer_ms = led_ctrl_norm_ms(runtime->pattern.on_ms);
        }

        return;
    }

    if ((runtime->timer_ms == 0U) && (runtime->pattern.hold_ms != 0U))
        g_led_ctrl.aux_req[aux_id].active = false;
}

static bool led_ctrl_main_find_highest(uint8_t *source_id, led_ctrl_main_request_t *request)
{
    uint8_t index;
    bool found = false;
    uint8_t best_priority = 0U;
    uint8_t best_source = LED_CTRL_INVALID_ID;

    for (index = 0U; index < LED_CTRL_MAIN_SOURCE_COUNT; index++)
    {
        if (g_led_ctrl.main_req[index].active == false)
            continue;

        if ((!found) ||
            (g_led_ctrl.main_req[index].priority > best_priority) ||
            ((g_led_ctrl.main_req[index].priority == best_priority) && (index < best_source)))
        {
            found = true;
            best_priority = g_led_ctrl.main_req[index].priority;
            best_source = index;
        }
    }

    if (found == false)
        return false;

    *source_id = best_source;
    *request = g_led_ctrl.main_req[best_source];
    return true;
}

static bool led_ctrl_main_runtime_matches(uint8_t source_id, const led_ctrl_main_request_t *request)
{
    return (g_led_ctrl.main_rt.source_id == source_id) &&
           (g_led_ctrl.main_rt.mode == request->mode) &&
           led_ctrl_pattern_equal(&g_led_ctrl.main_rt.pattern, &request->pattern);
}

static bool led_ctrl_aux_runtime_matches(uint8_t aux_id, const led_ctrl_aux_request_t *request)
{
    return (g_led_ctrl.aux_rt[aux_id].mode == request->mode) &&
           led_ctrl_pattern_equal(&g_led_ctrl.aux_rt[aux_id].pattern, &request->pattern);
}

led_ctrl_pattern_t led_ctrl_pattern_steady(void)
{
    led_ctrl_pattern_t pattern = {0};
    pattern.start_on = true;
    return pattern;
}

led_ctrl_pattern_t led_ctrl_pattern_hold(uint16_t hold_ms)
{
    led_ctrl_pattern_t pattern = {0};
    pattern.hold_ms = hold_ms;
    pattern.start_on = true;
    return pattern;
}

led_ctrl_pattern_t led_ctrl_pattern_blink(uint16_t on_ms,
                                          uint16_t off_ms,
                                          uint8_t pulse_count,
                                          bool start_on)
{
    led_ctrl_pattern_t pattern = {0};
    pattern.on_ms = on_ms;
    pattern.off_ms = off_ms;
    pattern.pulse_count = pulse_count;
    pattern.start_on = start_on;
    return pattern;
}

void led_ctrl_init(const led_ctrl_port_t *port)
{
    memset(&g_led_ctrl, 0, sizeof(g_led_ctrl));

    if (port != NULL)
    {
        g_led_ctrl.port = *port;
        g_led_ctrl.initialized = true;
        g_led_ctrl.force_apply = true;
        led_ctrl_main_enter_off();
    }
}

void led_ctrl_reset(void)
{
    uint8_t index;

    memset(g_led_ctrl.main_req, 0, sizeof(g_led_ctrl.main_req));
    memset(g_led_ctrl.aux_req, 0, sizeof(g_led_ctrl.aux_req));
    memset(g_led_ctrl.status_req, 0, sizeof(g_led_ctrl.status_req));
    led_ctrl_main_enter_off();

    for (index = 0U; index < LED_CTRL_AUX_COUNT; index++)
        led_ctrl_aux_enter_off(index);

    g_led_ctrl.busy = false;
    g_led_ctrl.force_apply = true;
}

void led_ctrl_tick(uint16_t tick_ms)
{
    uint8_t index;

    if ((g_led_ctrl.initialized == false) || (tick_ms == 0U))
        return;

    if (g_led_ctrl.main_rt.timer_ms > tick_ms)
        g_led_ctrl.main_rt.timer_ms -= tick_ms;
    else
        g_led_ctrl.main_rt.timer_ms = 0U;

    for (index = 0U; index < LED_CTRL_AUX_COUNT; index++)
    {
        if (g_led_ctrl.aux_rt[index].timer_ms > tick_ms)
            g_led_ctrl.aux_rt[index].timer_ms -= tick_ms;
        else
            g_led_ctrl.aux_rt[index].timer_ms = 0U;
    }
}

void led_ctrl_set_sleep(bool active)
{
    if (g_led_ctrl.sleep_active == active)
        return;

    g_led_ctrl.sleep_active = active;
    g_led_ctrl.force_apply = true;
}

void led_ctrl_main_set(uint8_t source_id,
                       uint8_t priority,
                       led_ctrl_main_mode_t mode,
                       const led_ctrl_pattern_t *pattern)
{
    if (source_id >= LED_CTRL_MAIN_SOURCE_COUNT)
        return;

    g_led_ctrl.main_req[source_id].active = true;
    g_led_ctrl.main_req[source_id].priority = priority;
    g_led_ctrl.main_req[source_id].mode = mode;
    g_led_ctrl.main_req[source_id].pattern = (pattern != NULL) ? *pattern : led_ctrl_pattern_steady();
}

void led_ctrl_main_clear(uint8_t source_id)
{
    if (source_id >= LED_CTRL_MAIN_SOURCE_COUNT)
        return;

    g_led_ctrl.main_req[source_id].active = false;
}

void led_ctrl_aux_set(uint8_t aux_id,
                      led_ctrl_aux_mode_t mode,
                      const led_ctrl_pattern_t *pattern)
{
    if (aux_id >= LED_CTRL_AUX_COUNT)
        return;

    g_led_ctrl.aux_req[aux_id].active = true;
    g_led_ctrl.aux_req[aux_id].mode = mode;
    g_led_ctrl.aux_req[aux_id].pattern = (pattern != NULL) ? *pattern : led_ctrl_pattern_steady();
}

void led_ctrl_aux_clear(uint8_t aux_id)
{
    if (aux_id >= LED_CTRL_AUX_COUNT)
        return;

    g_led_ctrl.aux_req[aux_id].active = false;
}

void led_ctrl_status_set(uint8_t status_id, bool on)
{
    if (status_id >= LED_CTRL_STATUS_COUNT)
        return;

    g_led_ctrl.status_req[status_id] = on;
}

void led_ctrl_status_clear(uint8_t status_id)
{
    led_ctrl_status_set(status_id, false);
}

bool led_ctrl_task(void)
{
    uint8_t index;
    uint8_t source_id = LED_CTRL_INVALID_ID;
    led_ctrl_main_request_t request = {0};
    bool main_red = false;
    bool main_green = false;

    if (g_led_ctrl.initialized == false)
        return false;

    led_ctrl_main_process_timeout();

    if (led_ctrl_main_find_highest(&source_id, &request))
    {
        if (!led_ctrl_main_runtime_matches(source_id, &request))
            led_ctrl_main_enter(source_id, &request);
    }
    else if (g_led_ctrl.main_rt.mode != LED_CTRL_MAIN_MODE_OFF)
    {
        led_ctrl_main_enter_off();
    }

    for (index = 0U; index < LED_CTRL_AUX_COUNT; index++)
    {
        led_ctrl_aux_process_timeout(index);

        if (g_led_ctrl.aux_req[index].active)
        {
            if (!led_ctrl_aux_runtime_matches(index, &g_led_ctrl.aux_req[index]))
                led_ctrl_aux_enter(index, &g_led_ctrl.aux_req[index]);
        }
        else if (g_led_ctrl.aux_rt[index].mode != LED_CTRL_AUX_MODE_OFF)
        {
            led_ctrl_aux_enter_off(index);
        }
    }

    led_ctrl_main_calc_outputs(&main_red, &main_green);

    led_ctrl_apply_output(main_red,
                          &g_led_ctrl.out_main[LED_CTRL_MAIN_CHANNEL_RED],
                          LED_CTRL_MAIN_CHANNEL_RED,
                          g_led_ctrl.port.main_write,
                          g_led_ctrl.port.main_prepare,
                          g_led_ctrl.port.main_release);

    led_ctrl_apply_output(main_green,
                          &g_led_ctrl.out_main[LED_CTRL_MAIN_CHANNEL_GREEN],
                          LED_CTRL_MAIN_CHANNEL_GREEN,
                          g_led_ctrl.port.main_write,
                          g_led_ctrl.port.main_prepare,
                          g_led_ctrl.port.main_release);

    for (index = 0U; index < LED_CTRL_AUX_COUNT; index++)
    {
        led_ctrl_apply_output(led_ctrl_aux_calc_output(index),
                              &g_led_ctrl.out_aux[index],
                              index,
                              g_led_ctrl.port.aux_write,
                              g_led_ctrl.port.aux_prepare,
                              g_led_ctrl.port.aux_release);
    }

    for (index = 0U; index < LED_CTRL_STATUS_COUNT; index++)
    {
        led_ctrl_apply_output(g_led_ctrl.status_req[index],
                              &g_led_ctrl.out_status[index],
                              index,
                              g_led_ctrl.port.status_write,
                              g_led_ctrl.port.status_prepare,
                              g_led_ctrl.port.status_release);
    }

    g_led_ctrl.force_apply = false;

    g_led_ctrl.busy = g_led_ctrl.main_rt.active;
    for (index = 0U; index < LED_CTRL_AUX_COUNT; index++)
    {
        if (g_led_ctrl.aux_rt[index].active)
        {
            g_led_ctrl.busy = true;
            break;
        }
    }

    return g_led_ctrl.busy;
}

bool led_ctrl_is_busy(void)
{
    return g_led_ctrl.busy;
}
