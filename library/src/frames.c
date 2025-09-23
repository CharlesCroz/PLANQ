#include "frames.h"
#include "crc.h"
#include <string.h>

PUS_errcode_e PUS_errcode;

/* Helper function */
static inline uint8_t __extract(uint8_t *arr, int offset, uint8_t mask, int shift){
    return (arr[offset] & mask) >> shift;
}

int PUS_from_raw(void *raw, 
                 int raw_length, 
                 PUS_header_s *PUS_metadata, 
                 void **data)
{
    /* Sanity */
    if(raw == NULL || raw_length < sizeof(PUS_primary_header_s) || PUS_metadata == NULL){
        PUS_errcode = ARG_ERROR;
        return -1;
    }
    
    PUS_metadata->prim.version_number         = __extract(raw, 0, 0b11100000, 5);
    PUS_metadata->prim.packet_type            = __extract(raw, 0, 0b00010000, 4);
    PUS_metadata->prim.secondary_header_flag  = __extract(raw, 0, 0b00001000, 3);
    PUS_metadata->prim.APID                   = __extract(raw, 0, 0b00000111, 0) * (1 << 8)
                                              + __extract(raw, 1, 0b11111111, 0);
    PUS_metadata->prim.sequence_flags         = __extract(raw, 2, 0b11000000, 6);
    PUS_metadata->prim.sequence_count         = __extract(raw, 2, 0b00111111, 0) * (1 << 8)
                                              + __extract(raw, 3, 0b11111111, 0);
    PUS_metadata->prim.packet_data_length     = __extract(raw, 4, 0b11111111, 0) * (1 << 8)
                                              + __extract(raw, 5, 0b11111111, 0)
                                              + 1;

    /* Space packet health check */
    if(raw_length < sizeof(PUS_primary_header_s) + PUS_metadata->prim.packet_data_length){
        PUS_errcode = BAD_LEN;
        return -1;
    }
    
    if(crc16(&((uint8_t *)raw)[sizeof(PUS_primary_header_s)], PUS_metadata->prim.packet_data_length, 0xFFFF) != 0){
        PUS_errcode = BAD_CRC;
        return -1;
    }
    
    /* TC */
    if(PUS_metadata->prim.packet_type == PUS_TC){
        if(raw_length < sizeof(PUS_primary_header_s) + sizeof(PUS_TC_header_s) + sizeof(PUS_crc_t)){
            PUS_errcode = BAD_LEN;
            return -1;
        }
        
        PUS_metadata->TC.PUS_version     = __extract(raw, 6, 0b11110000, 4);
        PUS_metadata->TC.ack_flags       = __extract(raw, 6, 0b00001111, 0);
        PUS_metadata->TC.service_type    = __extract(raw, 7, 0b11111111, 0);
        PUS_metadata->TC.service_subtype = __extract(raw, 8, 0b11111111, 0);
        PUS_metadata->TC.source_ID       = __extract(raw, 9, 0b11111111, 0);

        PUS_metadata->data_len = PUS_metadata->prim.packet_data_length - sizeof(PUS_TC_header_s) - sizeof(PUS_crc_t);
        
        if(data != NULL)
            *data = &((uint8_t *)raw)[sizeof(PUS_primary_header_s) + sizeof(PUS_TC_header_s)];
    }
    /* TM */
    else if(PUS_metadata->prim.packet_type == PUS_TM){
        if(raw_length < sizeof(PUS_primary_header_s) + sizeof(PUS_TM_header_s) + sizeof(PUS_crc_t)){
            PUS_errcode = BAD_LEN;
            return -1;
        }
        
        PUS_metadata->TM.PUS_version           = __extract(raw, 6, 0b11110000, 4);
        PUS_metadata->TM.time_reference_status = __extract(raw, 6, 0b00001111, 0);
        PUS_metadata->TM.service_type          = __extract(raw, 7, 0b11111111, 0);
        PUS_metadata->TM.service_subtype       = __extract(raw, 8, 0b11111111, 0);
        PUS_metadata->TM.destination_ID        = __extract(raw, 9, 0b11111111, 0);
        memcpy(&PUS_metadata->TM.time[0], &((uint8_t *)raw)[10], sizeof(PUS_metadata->TM.time));

        PUS_metadata->data_len = PUS_metadata->prim.packet_data_length - sizeof(PUS_TM_header_s) - sizeof(PUS_crc_t);
        
        if(data != NULL)
            *data = &((uint8_t *)raw)[sizeof(PUS_primary_header_s) + sizeof(PUS_TM_header_s)];
    }
    
    return 0;
}
