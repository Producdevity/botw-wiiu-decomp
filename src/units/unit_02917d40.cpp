#include "botw/sentinel_record.h"

extern "C" unsigned data_104f0fdc;

extern "C" float data_104f0fe0;

extern "C" float data_104f0fe4;

extern "C" unsigned data_104f0fe8;

extern "C" const float data_101644c0;

extern "C" const float data_101644c4;

extern "C" void fn_02917d40() {
    sentinel_record::initialize<&data_104f0fdc, &data_104f0fe0, &data_104f0fe4, &data_104f0fe8,
                                &data_101644c0, &data_101644c4>();
}
