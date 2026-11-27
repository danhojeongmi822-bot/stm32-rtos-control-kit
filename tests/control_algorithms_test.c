#include "CRC.h"
#include "PID.h"
#include "slope.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            fprintf(stderr, "Line %d: %s failed\n", __LINE__, #condition); \
            return 1; \
        } \
    } while (0)

static int close_to(float actual, float expected)
{
    return fabsf(actual - expected) < 0.0001f;
}

static int check_crc(void)
{
    uint8_t frame[] = "123456789";
    uint8_t crc8_frame[] = "123456789\xA1";
    uint8_t crc16_frame[] = "123456789\x91\x6F";

    CHECK(CRC8_Calc(frame, 9U, 0U) == 0xA1U);
    CHECK(CRC16_Calc(frame, 9U, 0xFFFFU) == 0x6F91U);
    CHECK(CRC8_Verify(crc8_frame, 10U, 0U));
    CHECK(CRC16_VerifyLE(crc16_frame, 11U, 0xFFFFU));

    crc8_frame[0] ^= 1U;
    crc16_frame[0] ^= 1U;
    CHECK(!CRC8_Verify(crc8_frame, 10U, 0U));
    CHECK(!CRC16_VerifyLE(crc16_frame, 11U, 0xFFFFU));
    return 0;
}

static int check_pid(void)
{
    PID_TypeDef pid = {0};
    PID_InitTypeDef config = {
        .Kp = 1.0f,
        .Ki = 0.5f,
        .OutputUpperLimit = 3.0f,
        .OutputLowerLimit = -3.0f,
        .ITermUpperLimit = 2.0f,
        .ITermLowerLimit = -2.0f,
    };

    PID_Init(&pid, &config);
    CHECK(close_to(PID_ComputeError(&pid, 1.0f), 1.5f));
    CHECK(close_to(PID_ComputeError(&pid, 4.0f), 3.0f));
    CHECK(close_to(pid.ITerm, 2.0f));
    CHECK(close_to(PID_ComputeError(&pid, -5.0f), -3.0f));
    CHECK(close_to(pid.ITerm, -2.0f));
    PID_Reset(&pid);
    CHECK(close_to(pid.ITerm, 0.0f));
    return 0;
}

static int check_slope(void)
{
    Slope_t slope;

    Slope_Init(&slope, 4.0f, 1.0f, 0.1f);
    CHECK(close_to(Slope_Calc(&slope, 2.0f), 0.4f));
    CHECK(close_to(Slope_Calc(&slope, 2.0f), 0.8f));
    CHECK(close_to(Slope_Calc(&slope, 2.0f), 1.0f));
    CHECK(close_to(Slope_Calc(&slope, -2.0f), 0.6f));
    Slope_Reset(&slope);
    CHECK(close_to(Slope_Calc(&slope, -0.2f), -0.2f));
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2) {
        if (strcmp(argv[1], "crc") == 0) return check_crc();
        if (strcmp(argv[1], "pid") == 0) return check_pid();
        if (strcmp(argv[1], "slope") == 0) return check_slope();
    }
    fprintf(stderr, "Usage: %s <crc|pid|slope>\n", argv[0]);
    return 1;
}
