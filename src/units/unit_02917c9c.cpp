#include "botw/sentinel_record.h"

extern "C" unsigned data_104f0fac;

extern "C" float data_104f0fb0;

extern "C" float data_104f0fb4;

extern "C" unsigned data_104f0fb8;

extern "C" const float data_10164418;

extern "C" const float data_1016441c;

extern "C" void fn_02917c9c() {
    sentinel_record::initialize<&data_104f0fac, &data_104f0fb0, &data_104f0fb4, &data_104f0fb8,
                                &data_10164418, &data_1016441c>();
}
