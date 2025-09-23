#ifndef PLANQ_CRC
#define PLANQ_CRC

#include <stdint.h>

uint16_t crc16(const uint8_t *data, uint32_t data_len, uint16_t seed);

#endif // PLANQ_CRC