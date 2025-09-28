#include <cstdio>
#include <cstdint>
#include <chrono>
#include <thread>
#include <time.h>
#include "LIN.h"
#include "CAN.h"
#include "hardware_configuration.h"

static volatile uint8_t average_temperature = 0;
static volatile uint8_t current_temperature = 0;

static volatile int64_t time_of_average_temperature_request = 0;
static volatile int64_t time_of_current_temperature_request = 0;

static inline void can_send_u8(uint32_t id, uint8_t value) {
    uint8_t buf[1] = { value };
    can_send_new_packet(id, CAN_DATA_FRAME, buf, 1);
}

static inline void can_send_u64(uint32_t id, uint64_t value) {
    uint8_t buf[8] = {
        static_cast<uint8_t>((value >> 56) & 0xFF),
        static_cast<uint8_t>((value >> 48) & 0xFF),
        static_cast<uint8_t>((value >> 40) & 0xFF),
        static_cast<uint8_t>((value >> 32) & 0xFF),
            
        static_cast<uint8_t>((value >> 24) & 0xFF),
        static_cast<uint8_t>((value >> 16) & 0xFF),
        static_cast<uint8_t>((value >> 8)  & 0xFF),
        static_cast<uint8_t>((value >> 0)  & 0xFF)
    };
    can_send_new_packet(id, CAN_DATA_FRAME, buf, 8);
}

void can_new_packet_isr(uint32_t id, CAN_FRAME_TYPES type, uint8_t *data, uint8_t len) {
    if (type == CAN_RTR_FRAME) {
        if (id == CAN_AVG_TEMPERATURE_11_SENSOR_ID) {
            can_send_u8(CAN_AVG_TEMPERATURE_11_SENSOR_ID, average_temperature);
            printf("[CAN sent] RTR average temperature: %u° C\n", average_temperature);
        } else if (id == CAN_CURRENT_TEMP_11_SENSOR_ID) {
            can_send_u8(CAN_CURRENT_TEMP_11_SENSOR_ID, current_temperature);
            printf("[CAN sent] RTR current temperature: %u° C\n", current_temperature);
        } else if (id == CAN_TIME_11_SENSOR_ID) {
            uint64_t current_time = TIME_NOW_S();
            can_send_u64(CAN_TIME_11_SENSOR_ID, current_time);
            printf("[CAN sent] RTR time: -> %lu seconds, ", current_time);
            print_time(current_time);
            printf("\n");
        }
    }
    can_clear_rx_packet_interrupt();
}

void lin_rx_isr(uint8_t id, uint8_t *data, uint8_t len) {
    if (id == LIN_AVG_TEMP_SENSOR_ID && len >= 1) {
        average_temperature = data[0];
        printf("[LIN received] Average Temperature: %u° C\n", average_temperature);
    } else if (id == LIN_CURRENT_TEMP_SENSOR_ID && len >= 1) {
        current_temperature = data[0];
        printf("[LIN received] Current Temperature: %u° C\n", current_temperature);
    }
    lin_clear_frame_resp_interrupt();
}

int main(int argc, char **argv) {

    lin_write_config(LIN_HW_ADDR, LIN_MASTER_CONFIG);
    lin_add_frame_resp_interrupt(lin_rx_isr);
    printf("LIN Initialized.\n");

    can_write_config(CAN_HARDWARE_REGISTER, CAN_CONFIG);
    can_add_filter(0, SENSOR_MASK, CAN_AVG_TEMPERATURE_11_SENSOR_ID);
    can_add_filter(1, SENSOR_MASK, CAN_CURRENT_TEMP_11_SENSOR_ID);
    can_add_filter(2, SENSOR_MASK, CAN_TIME_11_SENSOR_ID);
    can_add_rx_packet_interrupt(can_new_packet_isr);
    printf("CAN Initialized.\n");

    while (true) {
        time_of_average_temperature_request = TIME_NOW_S();
        lin_write_frame_header(LIN_AVG_TEMP_SENSOR_ID);

        time_of_current_temperature_request = TIME_NOW_S();
        lin_write_frame_header(LIN_CURRENT_TEMP_SENSOR_ID);

        SLEEP_MS(500);
    }
    return 0;
}
