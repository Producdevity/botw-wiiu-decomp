#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad18;

extern "C" float data_1050ad1c;

extern "C" float data_1050ad20;

extern "C" unsigned data_1050ad24;

extern "C" const float data_101ace4c;

extern "C" const float data_101ace50;

extern "C" void fn_02b3353c() {
    sentinel_record::initialize<&data_1050ad18, &data_1050ad1c, &data_1050ad20, &data_1050ad24,
                                &data_101ace4c, &data_101ace50>();
}
