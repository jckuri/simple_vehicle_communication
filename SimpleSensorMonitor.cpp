#include <cstdint>
#include <thread>
#include <chrono>
#include <cstdio>
#include <cstring>
#include "I2C.h"
#include "LIN.h"
#include "hardware_configuration.h"

#define ADC_ADDR 0x20
#define ADC_REG  0x00
#define SLEEP_DURATION_MS 1000

static uint8_t current_temperature = 0;
static constexpr size_t AVG_WIN = 16;
static uint8_t temperatures[AVG_WIN] = {};
static uint32_t n_temperatures = 0;
static uint8_t average_temperature = 0;

void lin_rx_isr(uint8_t id) {
    if (id == LIN_AVG_TEMP_SENSOR_ID) {
        lin_write_response_data(id, &average_temperature, 1);
        printf("[LIN sent] Average Temperature: %u° C\n", average_temperature);
    } else if (id == LIN_CURRENT_TEMP_SENSOR_ID) {
        lin_write_response_data(id, &current_temperature, 1);
        printf("[LIN sent] Current Temperature: %u° C\n", current_temperature);
    }
    lin_clear_rx_frame_interrupt();
}

#define MIN(x, y) (((x) < (y)) ? (x) : (y))

void register_temperature_and_compute_average() {
    temperatures[n_temperatures % AVG_WIN] = current_temperature;
    n_temperatures++;
    uint32_t sum = 0;
    uint8_t N = MIN(n_temperatures, AVG_WIN);
    for (int i = 0; i < N; i++)
        sum += temperatures[i];
    average_temperature = sum / N;
}

void print_information() {
    printf("Counter: %u, ADC Temperature: %u° C, Average Temperature: %u° C, Log: [", n_temperatures, current_temperature, average_temperature);
    for (int i = 0; i < AVG_WIN; i++)
        printf(" %u", temperatures[i]);
    printf(" ]\n");
}

int main(int argc, char **argv) {
    i2c_write_config(I2C_HW_ADDR, I2C_CONFIG);
    printf("I2C Initialized.\n");

    lin_write_config(LIN_HW_ADDR, LIN_CONFIG);
    lin_add_rx_frame_header_interrupt(lin_rx_isr);
    printf("LIN Initialized.\n");

    std::memset(temperatures, 0, sizeof(temperatures));

    while (true) {
        uint8_t reg = ADC_REG;
        i2c_write_data(ADC_ADDR, &reg, 1);
        i2c_read_data(ADC_ADDR, &current_temperature, 1);
        register_temperature_and_compute_average();
        print_information();        
        std::this_thread::sleep_for(std::chrono::milliseconds(SLEEP_DURATION_MS));
    }
}
