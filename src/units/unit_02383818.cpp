#include "botw/sentinel_record.h"

extern "C" unsigned data_104bd4b4;

extern "C" float data_104bd4b8;

extern "C" float data_104bd4bc;

extern "C" unsigned data_104bd4c0;

extern "C" const float data_100946d4;

extern "C" const float data_100946d8;

extern "C" void fn_02383818() {
    sentinel_record::initialize<&data_104bd4b4, &data_104bd4b8, &data_104bd4bc, &data_104bd4c0,
                                &data_100946d4, &data_100946d8>();
}
