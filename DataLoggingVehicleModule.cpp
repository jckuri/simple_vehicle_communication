#include <cstring>
#include <thread>
#include <cstdio>
#include <chrono>
#include <cstdint>
#include <time.h>
#include "SPI.h"
#include "CAN.h"
#include "hardware_configuration.h"

#define SPI_FLASH_DATA_PTS_PER_PAGE  (SPI_FLASH_PAGE_SIZE)
#define SPI_FLASH_PAGES_TOTAL        (SPI_FLASH_SZ / SPI_FLASH_PAGE_SIZE)

static volatile uint8_t average_temperature = 0;
static volatile uint8_t current_temperature = 0;
static volatile bool    average_temperature_ready = false;
static volatile bool    current_temperature_ready = false;

static volatile int64_t time_of_average_temperature_request = 0;
static volatile int64_t time_of_current_temperature_request = 0;
static volatile int64_t time_of_time_request = 0;

static void spi_flash_erase_page(uint8_t page) {
    uint8_t payload[1] = { page };
    SPI_xmit_t x{};
    x.cmd = SPI_FLASH_CMD_ERASE;
    x.len = sizeof(payload);
    x.data = payload;
    spi_write_data(&x, SPI_CS_1);
}

static void spi_flash_write_page(uint8_t page, const uint8_t* page_data) {
    uint8_t payload[1 + SPI_FLASH_PAGE_SIZE];
    payload[0] = page;
    memcpy(&payload[1], page_data, SPI_FLASH_PAGE_SIZE);
    SPI_xmit_t x{};
    x.cmd = SPI_FLASH_CMD_WRITE;
    x.len = sizeof(payload);        
    x.data = payload;
    spi_write_data(&x, SPI_CS_1);
}

static inline uint64_t byte_array_to_u64(const uint8_t ba[8]) {
    return  ((uint64_t)ba[0] << 56) |
            ((uint64_t)ba[1] << 48) |
            ((uint64_t)ba[2] << 40) |
            ((uint64_t)ba[3] << 32) |
            ((uint64_t)ba[4] << 24) |
            ((uint64_t)ba[5] << 16) |
            ((uint64_t)ba[6] <<  8) |
            ((uint64_t)ba[7] <<  0);
}

void can_packet_isr(uint32_t id, CAN_FRAME_TYPES type, uint8_t *data, uint8_t len) {
    if (type == CAN_DATA_FRAME && len >= 1) {
        if (id == CAN_AVG_TEMPERATURE_11_SENSOR_ID) {
            average_temperature = data[0];
            average_temperature_ready = true;
            printf("[CAN received] average temperature: %u° C\n", average_temperature);
        } else if (id == CAN_CURRENT_TEMP_11_SENSOR_ID) {
            current_temperature = data[0];
            current_temperature_ready = true;
            printf("[CAN received] current temperature: %u° C\n", current_temperature);
        } else if (id == CAN_TIME_11_SENSOR_ID) {
            uint64_t time_data = byte_array_to_u64(data);
            printf("[CAN received] TIME: %lu seconds, ", time_data);
            print_time(time_data);
            printf("\n");
        } else {
            printf("[CAN received] Unknown CAN DATA frame (id=0x%X)\n", id);
        }
    }
    can_clear_rx_packet_interrupt();
}

int main(int argc, char **argv) {

    spi_write_config(SPI_HARDWARE_REGISTER, SPI_CLK_1MHZ | SPI_CS_1);
    uint8_t  page_buffer[SPI_FLASH_PAGE_SIZE];
    size_t   page_fill = 0;
    uint16_t page_index = 0;
    //spi_flash_erase_page(static_cast<uint8_t>(page_index));
    printf("SPI initialized.\n");
    
    can_write_config(CAN_HARDWARE_REGISTER, CAN_CONFIG);
    can_add_filter(0, SENSOR_MASK, CAN_AVG_TEMPERATURE_11_SENSOR_ID);
    can_add_filter(1, SENSOR_MASK, CAN_CURRENT_TEMP_11_SENSOR_ID);
    can_add_filter(2, SENSOR_MASK, CAN_TIME_11_SENSOR_ID);
    can_add_rx_packet_interrupt(can_packet_isr);
    printf("CAN initialized.\n");

    while (true) {

        time_of_average_temperature_request = TIME_NOW_S();
        can_send_new_packet(CAN_AVG_TEMPERATURE_11_SENSOR_ID, CAN_RTR_FRAME, nullptr, 0);
        
        time_of_current_temperature_request = TIME_NOW_S();
        can_send_new_packet(CAN_CURRENT_TEMP_11_SENSOR_ID, CAN_RTR_FRAME, nullptr, 0);

        time_of_time_request = TIME_NOW_S();
        can_send_new_packet(CAN_TIME_11_SENSOR_ID, CAN_RTR_FRAME, nullptr, 0);

        SLEEP_MS(10);
        
        printf("[CAN sent] RTR frames.\n");

        if (average_temperature_ready) {
            average_temperature_ready = false;
            if (page_fill < SPI_FLASH_PAGE_SIZE) {
                page_buffer[page_fill++] = average_temperature;
            }
        }
        if (current_temperature_ready) {
            current_temperature_ready = false;
            if (page_fill < SPI_FLASH_PAGE_SIZE) {
                page_buffer[page_fill++] = current_temperature;
            }
        }

        if (page_fill == SPI_FLASH_PAGE_SIZE) {
            printf("[FLASH] Writing page %u with %zu bytes. Total pages: %u\n", page_index, page_fill, SPI_FLASH_PAGES_TOTAL);
            spi_flash_erase_page(static_cast<uint8_t>(page_index));
            spi_flash_write_page(static_cast<uint8_t>(page_index), page_buffer);
            page_index = (page_index + 1) % SPI_FLASH_PAGES_TOTAL;
            page_fill = 0;
            memset(page_buffer, 0xFF, sizeof(page_buffer));
        }

        SLEEP_MS(500);
    }

    return 0;
}
