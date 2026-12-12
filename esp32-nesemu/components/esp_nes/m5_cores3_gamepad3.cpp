#if 1 //only for m5faces gamepad3

#include <M5Faces.h>
//#include "M5FacesBase.hpp"

#include "m5_cores3_keyboard3.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#include "esp_err.h"
#include "esp_log.h"

extern "C" {
#include "osd.h" //osd_getinput
//extern void osd_getinput(void);

//===========FIXME:added
//from osd.h
typedef struct
{    
    bool    btn_select:1;
    bool    btn_start:1;
    bool    btn_up:1;
    bool    btn_down:1;
    bool    btn_right:1;
    bool    btn_left:1;

    bool    btn_a:1;
    bool    btn_b:1;
} gamepad_t;
extern /*static*/ gamepad_t app_gamepad;
//===========
}

uint32_t nes_input_state = 0xFFFFFFFF;  // All buttons released

//------------------------------

static const char* kTag = "faces3_keyboard3";

constexpr uint32_t kI2CFreq = 400000;
//#if defined(M5FACES_HOST_CORES3)
constexpr int kFacesSda = 12;
constexpr int kFacesScl = 11;
//#else
//constexpr int kFacesSda = 21;
//constexpr int kFacesScl = 22;
//#endif
constexpr uint8_t kAppAddress  = M5FACES_BOTTOM3_ADDR;

//#if defined(M5FACES_HOST_CORE2) || defined(M5FACES_HOST_CORES3)
	constexpr i2c_port_t faces_i2c_port = I2C_NUM_1;
//#else
//	constexpr i2c_port_t faces_i2c_port = I2C_NUM_0;
//#endif

static inline void delay(uint32_t milliseconds)
{
   vTaskDelay(pdMS_TO_TICKS(milliseconds));
}

void uint32_to_bin(uint32_t val, char *buf, bool use8) {
    for (int i = use8 ? 9 : 31; i >= 0; i--) {
        *buf++ = (val & (1u << i)) ? '1' : '0';
    }
    *buf = '\0';
}

static i2c_master_bus_handle_t _i2c_master_bus;
static M5Faces_Gamepad3 gamepad;
//static M5FacesPoller poller;
//static char old_label[256] = {0};
//int old_row = -1;
//int old_bit = -1;
//static uint32_t nes_input_state = 0xFFFFFFFF;

void setup(i2c_master_bus_handle_t bus) {
	i2c_master_bus_config_t bus_config = {
        .i2c_port          = faces_i2c_port,
        .sda_io_num        = static_cast<gpio_num_t>(kFacesSda),
        .scl_io_num        = static_cast<gpio_num_t>(kFacesScl),
        .clk_source        = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .intr_priority     = 0,
        .trans_queue_depth = 0,
        .flags =
            {
                .enable_internal_pullup = true,
                .allow_pd               = false,
            },
    };

	if (bus != nullptr) {
		_i2c_master_bus = bus;
	} else {
		esp_err_t ret = i2c_new_master_bus(&bus_config, &_i2c_master_bus);
		if (ret != ESP_OK) {
			ESP_LOGE(kTag, "Gamepad3 not found 0, Failed to create I2C master bus.");
			return;
		} else {
			ESP_LOGI(kTag, "Gamepad3 init success 0");
		}
	}
	if (gamepad.begin(_i2c_master_bus, kAppAddress, 100000) != M5FACES_OK) {
		ESP_LOGE(kTag, "Gamepad3 not found 1");
		return;
	} else {
		ESP_LOGI(kTag, "Gamepad3 init success 1");
	}
	if (gamepad.setMode(M5FACES_MODE_NORMAL) != M5FACES_OK) {
		ESP_LOGE(kTag, "Gamepad3 not found 2");
		return;
	} else {
		ESP_LOGI(kTag, "Gamepad3 init success 2 end");
	}
}

void loop() {
	//ESP_LOGI(kTag, "kkk loop 1");
    //delay(5000);
	//ESP_LOGI(kTag, "kkk loop 2");
    //delay(5000);
    if (gamepad.update()) {
        //int c = gamepad.getKey();
        //ESP_LOGI(kTag, "gamepad.getKey(): %d", c);
        //ESP_LOGI(kTag, "gamepad.isButtonPressed(GAMEPAD3_BTN_A): %d", gamepad.isButtonPressed(GAMEPAD3_BTN_A) ? 1 : 0);


//g_gamepad.isButtonPressed(button)
		//log_pt("FV_INPUT_SYNC model=Gamepad3 raw=0x%02X dispatched=0", g_gamepad.getKey());
//    GAMEPAD3_BTN_UP     = (1 << 0),  // 方向上 / Up
//    GAMEPAD3_BTN_DOWN   = (1 << 1),  // 方向下 / Down
//    GAMEPAD3_BTN_LEFT   = (1 << 2),  // 方向左 / Left
//    GAMEPAD3_BTN_RIGHT  = (1 << 3),  // 方向右 / Right
//    GAMEPAD3_BTN_A      = (1 << 4),  // A 键
//    GAMEPAD3_BTN_B      = (1 << 5),  // B 键
//    GAMEPAD3_BTN_SELECT = (1 << 6),  // SELECT
//    GAMEPAD3_BTN_START  = (1 << 7),  // START
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_UP)) {
			nes_input_state &= ~(1UL << 0);
		} else {
			nes_input_state |= (1UL << 0);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_DOWN)) {
			nes_input_state &= ~(1UL << 1);
		} else {
			nes_input_state |= (1UL << 1);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_LEFT)) {
			nes_input_state &= ~(1UL << 2);
		} else {
			nes_input_state |= (1UL << 2);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_RIGHT)) {
			nes_input_state &= ~(1UL << 3);
		} else {
			nes_input_state |= (1UL << 3);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_A)) {
			nes_input_state &= ~(1UL << 6);
		} else {
			nes_input_state |= (1UL << 6);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_B)) {
			nes_input_state &= ~(1UL << 7);
		} else {
			nes_input_state |= (1UL << 7);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_SELECT)) {
			nes_input_state &= ~(1UL << 4);
		} else {
			nes_input_state |= (1UL << 4);
		}
		if (gamepad.isButtonPressed(GAMEPAD3_BTN_START)) {
			nes_input_state &= ~(1UL << 5);
		} else {
			nes_input_state |= (1UL << 5);
		}
		app_gamepad.btn_up = (((nes_input_state >> 0) & 1) ? false : true);
		app_gamepad.btn_down = (((nes_input_state >> 1) & 1) ? false : true);
		app_gamepad.btn_left = (((nes_input_state >> 2) & 1) ? false : true);
		app_gamepad.btn_right = (((nes_input_state >> 3) & 1) ? false : true);

		app_gamepad.btn_select = (((nes_input_state >> 4) & 1) ? false : true);
		app_gamepad.btn_start = (((nes_input_state >> 5) & 1) ? false : true);
		app_gamepad.btn_a = (((nes_input_state >> 6) & 1) ? false : true);
		app_gamepad.btn_b = (((nes_input_state >> 7) & 1) ? false : true);

		//extern void osd_getinput(void);
		osd_getinput();
		ESP_LOGI(kTag, "gamepad.getKey(): 0x%02X", gamepad.getKey());
	}
	//ESP_LOGI(kTag, "kkk");
    delay(5);
}

//don't be too large, (?) (8192 * 16) is bad ???
#define ECHO_TASK_STACK_SIZE (8192 * 2) 
static void echo_task(void *arg)
{
	for (;;) {
		loop();
	}
}
void app_i2c_keyboard_init(i2c_master_bus_handle_t bus) {
	setup(bus);
	ESP_LOGI(kTag, "echo_task 1");
	xTaskCreate(echo_task, "echo_task", ECHO_TASK_STACK_SIZE, NULL, 10, NULL);
}
#endif
