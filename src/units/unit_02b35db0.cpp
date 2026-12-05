#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ae40;

extern "C" float data_1050ae44;

extern "C" float data_1050ae48;

extern "C" unsigned data_1050ae4c;

extern "C" const float data_101ad378;

extern "C" const float data_101ad37c;

extern "C" void fn_02b35db0() {
    sentinel_record::initialize<&data_1050ae40, &data_1050ae44, &data_1050ae48, &data_1050ae4c,
                                &data_101ad378, &data_101ad37c>();
}
