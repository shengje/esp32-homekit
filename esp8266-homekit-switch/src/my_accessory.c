/*
 * my_accessory.c
 * HomeKit 配件定義。必須放在 .c 檔（C 語言），
 * 因為 HOMEKIT_ACCESSORY 巨集會重複指定 .category，
 * C 允許後者覆蓋，C++ 會編譯錯誤。
 */

#include <homekit/homekit.h>
#include <homekit/characteristics.h>
#include <stdio.h>

void my_accessory_identify(homekit_value_t _value) {
    printf("accessory identify\n");
}

// 開關狀態，setter 由主程式在 setup() 裡掛上
homekit_characteristic_t cha_switch_on = HOMEKIT_CHARACTERISTIC_(ON, false);
homekit_characteristic_t cha_name = HOMEKIT_CHARACTERISTIC_(NAME, "DIY Switch");

homekit_accessory_t *accessories[] = {
    HOMEKIT_ACCESSORY(.id=1, .category=homekit_accessory_category_switch, .services=(homekit_service_t*[]) {
        HOMEKIT_SERVICE(ACCESSORY_INFORMATION, .characteristics=(homekit_characteristic_t*[]) {
            HOMEKIT_CHARACTERISTIC(NAME, "NodeMCU Switch"),
            HOMEKIT_CHARACTERISTIC(MANUFACTURER, "DIY"),
            HOMEKIT_CHARACTERISTIC(SERIAL_NUMBER, "ESP8266-01"),
            HOMEKIT_CHARACTERISTIC(MODEL, "NodeMCU"),
            HOMEKIT_CHARACTERISTIC(FIRMWARE_REVISION, "1.0"),
            HOMEKIT_CHARACTERISTIC(IDENTIFY, my_accessory_identify),
            NULL
        }),
        HOMEKIT_SERVICE(SWITCH, .primary=true, .characteristics=(homekit_characteristic_t*[]) {
            &cha_name,
            &cha_switch_on,
            NULL
        }),
        NULL
    }),
    NULL
};

homekit_server_config_t config = {
    .accessories = accessories,
    .password = "482-63-917"
};
