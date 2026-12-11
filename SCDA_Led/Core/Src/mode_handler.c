/*
 * mode_handler.c
 *
 *  Created on: Jun 29, 2026
 *      Author: VirtWin10
 */


#include "mode_handler.h"
#include "ws2812.h"

static void Led_SetColor(_State_led *led, uint32_t color) {
    led->R = (uint8_t)(color >> 16);
    led->G = (uint8_t)(color >> 8);
    led->B = (uint8_t)color;
}

static void Led_SetState(_State_led *led, uint8_t status, uint32_t color) {
    led->status = status;
    Led_SetColor(led, color);
}

static void Led_StartCheck(_State_led *led, const _State_mode *mode) {
    led->state_check = SOCKET_CHECK;
    Led_SetState(led, mode->status[0], mode->collor_led_on);
}

static void Led_ApplyExplicit(_State_led *led, uint8_t requested, uint8_t flash_status, uint32_t color) {
    if (requested == STATUS_LED_FLASH && led->status != flash_status)
        Led_SetState(led, flash_status, color);
    else if (requested == STATUS_LED_ON)
        Led_SetState(led, STATUS_LED_ON, color);
}

static void Led_ApplyMulti(_State_led *led, uint8_t requested, uint8_t flash_status, uint32_t color) {
    if (requested == STATUS_LED_ON)
        Led_SetState(led, STATUS_LED_ON, color);
    else if (led->status != flash_status)
        Led_SetState(led, flash_status, color);
}

static void Led_ApplySelfTest(_State_led *led, uint8_t requested, uint8_t flash_status, uint32_t color) {
    if (requested <= STATUS_LED_ON)
        Led_SetState(led, STATUS_LED_ON, color);
    else if (led->status != flash_status)
        Led_SetState(led, flash_status, color);
}

static void Led_Write(const _State_led *led, uint8_t socket) {
    ws2812_pixel_rgb_to_buf_dma(led->R, led->G, led->B, socket);
}

static void Mode_Advance(_State_mode *mode) {
    if (mode->current_led < mode->count_SEQ - 1)
        ++mode->current_led;
    else
        mode->ready = STATE_READY;
}

static void Mode_FinishSequence(const _State_mode *mode, _State_led *leds) {
    if (mode->mode[1] == FINISH_MODE && mode->ready == STATE_READY) {
        ws2812_init();
        ws2812_update();
        const size_t legacy_clear_size = sizeof(leds);
        memset(leds, 0, legacy_clear_size);
    } else {
        ws2812_update();
        ws2812_setting_flash(leds);
    }
}

uint8_t Mode_Handler(_State_mode *State_mode, _State_led *State_led) {
    if (State_mode->ready == STATE_READY_WORK || (State_mode->mode[1] == WORKING_MODE && State_mode->ready == STATE_READY)) {
        switch (State_mode->mode[0]) {
        case SEQUENCE_MOD:
            Run_mode_sequence(State_mode, State_led);
            break;
        case SINGLE_MOD:
            Run_mode_single(State_mode, State_led);
            break;
        case MULTI_MOD:
            Run_mode_multi(State_mode, State_led);
            break;
        case SELF_MOD:
            if (State_mode->flag_tst == STATE_READY_WORK)
                Run_mode_SelfTest(State_mode, State_led);
            break;
        default:
            break;
        }
    }
    return HAL_OK;
}


void Run_mode_sequence(_State_mode *mode, _State_led *leds) {

    if (mode->count_SEQ == 0)
        return;

    if (!leds[mode->SEQ[0]].state_check)
        Led_StartCheck(&leds[mode->SEQ[0]], mode);

    CheckState_MUX(leds);
    for (uint8_t i = 0; i <= mode->current_led; ++i) {
        const uint8_t index = mode->SEQ[i];
        _State_led *led = &leds[index];
        if (led->state_check == SOCKET_COMPLETE && led->state_close == SOCKET_OPEN)
            Led_ApplyExplicit(led, mode->status[2], STATUS_LED_FLASH_ERR, mode->collor_err);
        else if (mode->current_led > i && led->state_check >= SOCKET_COMPLETE && led->state_close == SOCKET_CLOSE)
            Led_ApplyExplicit(led, mode->status[1], STATUS_LED_FLASH_CLOSE, mode->collor_led_off);
        else if (mode->current_led == i) {
            if (led->state_check == SOCKET_CHECK && led->state_close == SOCKET_CLOSE) {
            	led->state_check = SOCKET_COMPLETE;
                Led_ApplyExplicit(led, mode->status[1], STATUS_LED_FLASH_CLOSE, mode->collor_led_off);
                Mode_Advance(mode);
            } else {
                led->state_check = SOCKET_CHECK;
                Led_ApplyExplicit(led, mode->status[0], STATUS_LED_FLASH, mode->collor_led_on);
            }
        }
        Led_Write(led, index);
    }
    Mode_FinishSequence(mode, leds);
}

void Run_mode_single(_State_mode *mode, _State_led *leds) {
    if (mode->count_SEQ == 0) {
        return;
    }

    if (!leds[mode->SEQ[0]].state_check) {
        Led_StartCheck(&leds[mode->SEQ[0]], mode);
    }
    CheckState_MUX(leds);
    for (uint8_t i = 0; i <= mode->current_led; ++i) {
        _State_led *led = &leds[mode->SEQ[i]];
        if (led->state_check == SOCKET_COMPLETE && led->state_close == SOCKET_OPEN) {
            if (mode->current_led != i)
                mode->flag_err = 0;

            leds[mode->SEQ[mode->current_led]].status = STATUS_LED_OFF;
            mode->current_led = i;
            Led_ApplyExplicit(led,mode->status[2],STATUS_LED_FLASH_ERR,mode->collor_err);

            if (!mode->flag_err) {
                ws2812_init();
                i = 0;
                mode->flag_err = 1;
            }
        } else if (mode->current_led > i)
            Led_ApplyExplicit(led,mode->status[1],STATUS_LED_FLASH_CLOSE,mode->collor_led_off);
        else if (mode->current_led == i) {
            if (led->state_check == SOCKET_CHECK && led->state_close == SOCKET_CLOSE) {
                mode->flag_err = 0;
                led->state_check = SOCKET_COMPLETE;
                Led_ApplyExplicit(led, mode->status[1],STATUS_LED_FLASH_CLOSE, mode->collor_led_off);
                Mode_Advance(mode);
            } else {
                led->state_check = SOCKET_CHECK;
                Led_ApplyExplicit(led, mode->status[0],STATUS_LED_FLASH, mode->collor_led_on);
            }
        }
        Led_Write(&leds[mode->SEQ[i]], mode->SEQ[i]);
    }
    Mode_FinishSequence(mode, leds);
}

void Run_mode_multi(_State_mode *mode, _State_led *leds) {

    uint8_t completed = 0;
    if (mode->count_SEQ == 0 || !(mode->mode[1] || mode->ready))
        return;

    if (!leds[mode->SEQ[0]].state_check) {
        for (uint8_t i = 0; i < mode->count_SEQ; ++i)
            Led_StartCheck(&leds[mode->SEQ[i]], mode);
    }
    CheckState_MUX(leds);
    for (uint8_t i = 0; i < mode->count_SEQ; ++i) {
        const uint8_t socket = mode->SEQ[i];
        _State_led *led = &leds[socket];

        if (led->state_close == SOCKET_CLOSE && led->state_check >= SOCKET_CHECK) {
            Led_ApplyMulti(led, mode->status[1], STATUS_LED_FLASH_CLOSE, mode->collor_led_off);
            led->state_check = SOCKET_COMPLETE;
            ++completed;
        } else if (led->state_close == SOCKET_OPEN && led->state_check == SOCKET_COMPLETE)
            Led_ApplyMulti(led, mode->status[2], STATUS_LED_FLASH_ERR,mode->collor_err);
         else {
            Led_ApplyMulti(led, mode->status[0], STATUS_LED_FLASH,
                           mode->collor_led_on);
        }
        Led_Write(led, socket);
    }
    ws2812_setting_flash(leds);
    ws2812_update();

    if (completed == mode->count_SEQ) {
        mode->ready = STATE_READY;
        if (mode->mode[1] != WORKING_MODE) {
            ws2812_init();
            ws2812_update();
        }
    }
}

void Run_mode_SelfTest(_State_mode *mode, _State_led *leds) {
    uint8_t completed = 0;
    if (!mode->flag_tst || mode->ready != WORKING_MODE)
        return;

    if (!leds[0].state_check) {
        for (uint8_t i = 0; i < SOCKET_COUNT; ++i)
            Led_StartCheck(&leds[i], mode);
    }
    CheckState_MUX(leds);

    for (uint8_t i = 0; i < SOCKET_COUNT; ++i) {
        _State_led *led = &leds[i];
        if (led->state_close == SOCKET_CLOSE ||led->state_check == SOCKET_COMPLETE) {
            Led_ApplySelfTest(led, mode->status[1], STATUS_LED_FLASH_CLOSE, mode->collor_led_off);
            led->state_check = SOCKET_COMPLETE;
            ++completed;
        } else
            Led_ApplySelfTest(led, mode->status[0], STATUS_LED_FLASH, mode->collor_led_on);
        Led_Write(led, i);
    }
    ws2812_setting_flash(leds);
    ws2812_update();

    if (completed == SOCKET_COUNT) {
        mode->flag_tst = STATE_READY;
        mode->ready = STATE_READY;
        ws2812_init();
        ws2812_update();
    }
}

