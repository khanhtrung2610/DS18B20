#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "onewire.h"

/* GPIO cho từng DS18B20 */
#define DS1_GPIO GPIO_NUM_16
#define DS2_GPIO GPIO_NUM_17
#define DS3_GPIO GPIO_NUM_5
#define DS4_GPIO GPIO_NUM_18
#define DS5_GPIO GPIO_NUM_19

/* Hàm đọc nhiệt độ 1 DS18B20 */
float ds18b20_read_temp(gpio_num_t gpio)
{
    uint8_t data[9];

    /* Reset + Convert T */
    if (!onewire_reset(gpio)) {
        printf("DS18B20 not found on GPIO %d\n", gpio);
        return -1000.0;
    }

    uint8_t cmd1[] = {0xCC, 0x44}; // Skip ROM + Convert T
    onewire_write_bytes(gpio, cmd1, 2);

    vTaskDelay(pdMS_TO_TICKS(750)); // chờ đo xong

    /* Reset + Read Scratchpad */
    if (!onewire_reset(gpio)) {
        printf("DS18B20 read error on GPIO %d\n", gpio);
        return -1000.0;
    }

    uint8_t cmd2[] = {0xCC, 0xBE}; // Skip ROM + Read Scratchpad
    onewire_write_bytes(gpio, cmd2, 2);

    onewire_read_bytes(gpio, data, 9);

    int16_t raw = (data[1] << 8) | data[0];
    return raw / 16.0;
}

/* Đọc cụm 5 cảm biến */
void read_temp_cluster(void)
{
    float t1 = ds18b20_read_temp(DS1_GPIO);
    float t2 = ds18b20_read_temp(DS2_GPIO);
    float t3 = ds18b20_read_temp(DS3_GPIO);
    float t4 = ds18b20_read_temp(DS4_GPIO);
    float t5 = ds18b20_read_temp(DS5_GPIO);

    printf("==== TEMP CLUSTER ====\n");
    printf("DS1 (GPIO16): %.2f C\n", t1);
    printf("DS2 (GPIO17): %.2f C\n", t2);
    printf("DS3 (GPIO5 ): %.2f C\n", t3);
    printf("DS4 (GPIO18): %.2f C\n", t4);
    printf("DS5 (GPIO19): %.2f C\n", t5);
    printf("======================\n\n");
}

void app_main(void)
{
    printf("DS18B20 temperature cluster start\n");

    while (1) {
        read_temp_cluster();
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
