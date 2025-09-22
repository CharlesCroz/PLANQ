// Start Library Core (packet primary check and routing to process)
// Start X
// Start Y
// Start ...

#include "frames.h"
#include <stdio.h>

int main(int argc, char **argv){
    uint8_t raw[] = {
        0x0B, 0x02, 0x01, 0x01, 0x00, 0x0F, 0x0B, 0xAB, 0xCD, 0x42, 0x01, 0x02,
        0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
    };
    uint8_t *data;
    PUS_header_s header = {0};
    if(PUS_from_raw(raw, sizeof(raw), &header, (void *)&data)){
        printf("NOK\n");
    }else{
        printf("OK\n");
        printf("Version num : 0x%X\n", header.prim.version_number);
        printf("Packet Type : 0x%X\n", header.prim.packet_type);
        printf("Sec header  : 0x%X\n", header.prim.secondary_header_flag);
        printf("APID        : 0x%X\n", header.prim.APID);
        printf("Seq flags   : 0x%X\n", header.prim.sequence_flags);
        printf("Seq count   : 0x%X\n", header.prim.sequence_count);
        printf("CRC         : 0x%X\n", header.crc);
        printf("Data len    : 0x%X\n", header.data_len);
        
        if(header.prim.packet_type == PUS_TC){
            printf("======= TC =======\n");
            printf("PUS version     : 0x%X\n", header.TC.PUS_version);
            printf("Ack flags       : 0x%X\n", header.TC.ack_flags);
            printf("Service type    : 0x%X\n", header.TC.service_type);
            printf("Service subtype : 0x%X\n", header.TC.service_subtype);
            printf("Source ID       : 0x%X\n", header.TC.source_ID);
        }else{
            printf("======= TM =======\n");
            printf("PUS version     : 0x%X\n", header.TM.PUS_version);
            printf("Time Ref Status : 0x%X\n", header.TM.time_reference_status);
            printf("Service type    : 0x%X\n", header.TM.service_type);
            printf("Service subtype : 0x%X\n", header.TM.service_subtype);
            printf("Destination ID  : 0x%X\n", header.TM.destination_ID);
            printf("Time            : 0x");
            for(int i = 0 ; i < sizeof(header.TM.time); i++)
                printf("%02X", header.TM.time[i]);
            printf("\n");
        }
        
        printf("======= Data =======\n");
        for(int i = 0; i < header.data_len; i++){
            if(i % 8 == 0) printf("%s[0x%04X] ", i?"\n":"", i);
            printf("%02X ", data[i]);
        }
        printf("\n");
    }
    return 0;
}
