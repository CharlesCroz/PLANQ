#ifndef PLANQ_CRC
#define PLANQ_CRC

#include <stdint.h>

// Optional parameters for macro expansion
struct crc16_opt_param_s
{
    uint16_t seed;
};

uint16_t crc16_opt(const uint8_t *data, uint32_t data_len, struct crc16_opt_param_s crc16_opt_param);
#define crc16(data, data_len, ...)\
    crc16_opt(data, data_len, (struct crc16_opt_param_s){.seed = 0xFFFF, __VA_ARGS__})

#endif // PLANQ_CRC