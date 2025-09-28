#include <time.h>
#include <inttypes.h>
#include "CAN.h"
#include "LIN.h"
#include "I2C.h"

constexpr uint32_t I2C_HW_ADDR = 0xFF000030;
constexpr uint32_t I2C_CONFIG = I2C_CLK_100KHZ | I2C_HOST | I2C_IDLE_LOW | 
    I2C_CLK_RISING_EDGE;

constexpr uint32_t LIN_HW_ADDR = 0xFF000040;
constexpr uint32_t LIN_CONFIG = LIN_BAUD_RATE_9600 | LIN_START_BITS_1 | 
    LIN_STOP_BITS_1 | LIN_DATA_BITS_8 | LIN_PARITY_NONE | LIN_NO_FLOW_CONTROL | 
    LIN_MODE_FOLLOWER;
constexpr uint32_t LIN_MASTER_CONFIG = LIN_BAUD_RATE_9600 | LIN_START_BITS_1 | 
    LIN_STOP_BITS_1 | LIN_DATA_BITS_8 | LIN_PARITY_NONE | LIN_NO_FLOW_CONTROL | 
    LIN_MODE_LEADER;

constexpr uint32_t CAN_CONFIG = CAN_BAUD_RATE_100K | CAN_FORMAT_11BIT;
#define SENSOR_MASK 0x7FF

#define SLEEP_MS(ms) std::this_thread::sleep_for(std::chrono::milliseconds(ms))

#define TIME_NOW_S() std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count()

void print_time(uint64_t time_data) {
    time_t tt = (time_t)time_data;
    struct tm tm_buf;
    struct tm *tm = localtime_r(&tt, &tm_buf);
    char time_string[64];
    strftime(time_string, sizeof time_string, "%Y-%m-%d %H:%M:%S", tm);
    printf("%s", time_string);
}
