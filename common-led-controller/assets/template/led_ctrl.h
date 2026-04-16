#ifndef LED_CTRL_H
#define LED_CTRL_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LED_CTRL_MAIN_SOURCE_COUNT 8U
#define LED_CTRL_AUX_COUNT         4U
#define LED_CTRL_STATUS_COUNT      4U
#define LED_CTRL_PULSE_CONTINUOUS  0U

typedef enum
{
    LED_CTRL_MAIN_CHANNEL_RED = 0,
    LED_CTRL_MAIN_CHANNEL_GREEN,
    LED_CTRL_MAIN_CHANNEL_COUNT,
} led_ctrl_main_channel_t;

typedef enum
{
    LED_CTRL_MAIN_MODE_OFF = 0,
    LED_CTRL_MAIN_MODE_RED_ON,
    LED_CTRL_MAIN_MODE_GREEN_ON,
    LED_CTRL_MAIN_MODE_BOTH_ON,
    LED_CTRL_MAIN_MODE_RED_BLINK,
    LED_CTRL_MAIN_MODE_GREEN_BLINK,
    LED_CTRL_MAIN_MODE_BOTH_BLINK,
    LED_CTRL_MAIN_MODE_RG_TOGGLE,
} led_ctrl_main_mode_t;

typedef enum
{
    LED_CTRL_AUX_MODE_OFF = 0,
    LED_CTRL_AUX_MODE_ON,
    LED_CTRL_AUX_MODE_BLINK,
} led_ctrl_aux_mode_t;

typedef struct
{
    uint16_t on_ms;
    uint16_t off_ms;
    uint16_t hold_ms;
    uint8_t pulse_count;
    bool start_on;
} led_ctrl_pattern_t;

typedef void (*led_ctrl_write_fn_t)(uint8_t id, bool on);
typedef void (*led_ctrl_hook_fn_t)(uint8_t id);

typedef struct
{
    led_ctrl_write_fn_t main_write;
    led_ctrl_hook_fn_t main_prepare;
    led_ctrl_hook_fn_t main_release;

    led_ctrl_write_fn_t aux_write;
    led_ctrl_hook_fn_t aux_prepare;
    led_ctrl_hook_fn_t aux_release;

    led_ctrl_write_fn_t status_write;
    led_ctrl_hook_fn_t status_prepare;
    led_ctrl_hook_fn_t status_release;
} led_ctrl_port_t;

void led_ctrl_init(const led_ctrl_port_t *port);
void led_ctrl_reset(void);

void led_ctrl_tick(uint16_t tick_ms);
bool led_ctrl_task(void);
bool led_ctrl_is_busy(void);

void led_ctrl_set_sleep(bool active);

void led_ctrl_main_set(uint8_t source_id,
                       uint8_t priority,
                       led_ctrl_main_mode_t mode,
                       const led_ctrl_pattern_t *pattern);
void led_ctrl_main_clear(uint8_t source_id);

void led_ctrl_aux_set(uint8_t aux_id,
                      led_ctrl_aux_mode_t mode,
                      const led_ctrl_pattern_t *pattern);
void led_ctrl_aux_clear(uint8_t aux_id);

void led_ctrl_status_set(uint8_t status_id, bool on);
void led_ctrl_status_clear(uint8_t status_id);

led_ctrl_pattern_t led_ctrl_pattern_steady(void);
led_ctrl_pattern_t led_ctrl_pattern_hold(uint16_t hold_ms);
led_ctrl_pattern_t led_ctrl_pattern_blink(uint16_t on_ms,
                                          uint16_t off_ms,
                                          uint8_t pulse_count,
                                          bool start_on);

#ifdef __cplusplus
}
#endif

#endif
