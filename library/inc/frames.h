#ifndef PLANQUE_PACKETS
#define PLANQUE_PACKETS

#include <stdint.h>
#include <stddef.h>

#define PUS_TC 1
#define PUS_TM 0

typedef enum PUS_errcode_e {
    UNDEF,
    ARG_ERROR,
    BAD_LEN,
    BAD_SP_VERSION,
    BAD_PUS_VERSION,
    BAD_CRC,
} PUS_errcode_e;

extern PUS_errcode_e PUS_errcode; 

typedef struct PUS_primary_header_s {
    uint16_t version_number : 3;
    uint16_t packet_type : 1;
    uint16_t secondary_header_flag : 1;
    uint16_t APID : 11;
    uint16_t sequence_flags : 2;
    uint16_t sequence_count : 14;
    uint16_t packet_data_length : 16;
} PUS_primary_header_s;

typedef struct PUS_TC_header_s {
    uint8_t PUS_version : 4;
    uint8_t ack_flags : 4;
    uint8_t service_type : 8;
    uint8_t service_subtype : 8;
    uint8_t source_ID : 8;
} PUS_TC_header_s;

typedef struct PUS_TM_header_s {
    uint8_t PUS_version : 4;
    uint8_t time_reference_status : 4;
    uint8_t service_type : 8;
    uint8_t service_subtype : 8;
    uint8_t destination_ID : 8;
    uint8_t time[7];
} PUS_TM_header_s;

typedef uint16_t PUS_crc_t;

typedef struct PUS_header_s {
    PUS_primary_header_s prim;
    union 
    {
        PUS_TC_header_s TC;
        PUS_TM_header_s TM;
    };
    uint32_t data_len;
} PUS_header_s;

int PUS_from_raw(void *raw, int raw_length, PUS_header_s *PUS_metadata, void **data);


#endif // PLANQUE_PACKETS