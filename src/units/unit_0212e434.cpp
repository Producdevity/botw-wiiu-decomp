#include "botw/sentinel_record.h"

extern "C" unsigned data_104a0b40;

extern "C" float data_104a0b44;

extern "C" float data_104a0b48;

extern "C" unsigned data_104a0b4c;

extern "C" const float data_10028528;

extern "C" const float data_1002852c;

extern "C" void fn_0212e434() {
    sentinel_record::initialize<&data_104a0b40, &data_104a0b44, &data_104a0b48, &data_104a0b4c,
                                &data_10028528, &data_1002852c>();
}
