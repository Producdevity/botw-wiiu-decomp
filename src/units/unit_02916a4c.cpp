#include "botw/sentinel_record.h"

extern "C" unsigned data_104f0f58;

extern "C" float data_104f0f5c;

extern "C" float data_104f0f60;

extern "C" unsigned data_104f0f64;

extern "C" const float data_10163f54;

extern "C" const float data_10163f58;

extern "C" void fn_02916a4c() {
    sentinel_record::initialize<&data_104f0f58, &data_104f0f5c, &data_104f0f60, &data_104f0f64,
                                &data_10163f54, &data_10163f58>();
}
