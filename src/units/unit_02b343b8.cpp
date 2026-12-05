#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad98;

extern "C" float data_1050ad9c;

extern "C" float data_1050ada0;

extern "C" unsigned data_1050ada4;

extern "C" const float data_101acff0;

extern "C" const float data_101acff4;

extern "C" void fn_02b343b8() {
    sentinel_record::initialize<&data_1050ad98, &data_1050ad9c, &data_1050ada0, &data_1050ada4,
                                &data_101acff0, &data_101acff4>();
}
