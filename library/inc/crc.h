#ifndef PLANQUE_CRC
#define PLANQUE_CRC

#include <stdint.h>

uint16_t crc16(const uint8_t *data, uint32_t data_len, uint16_t seed);

#endif // PLANQUE_CRC