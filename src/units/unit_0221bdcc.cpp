#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad708;

extern "C" float data_104ad70c;

extern "C" float data_104ad710;

extern "C" unsigned data_104ad714;

extern "C" const float data_10058778;

extern "C" const float data_1005877c;

extern "C" void fn_0221bdcc() {
    sentinel_record::initialize<&data_104ad708, &data_104ad70c, &data_104ad710, &data_104ad714,
                                &data_10058778, &data_1005877c>();
}
