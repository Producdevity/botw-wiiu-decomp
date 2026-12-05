#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad6e8;

extern "C" float data_104ad6ec;

extern "C" float data_104ad6f0;

extern "C" unsigned data_104ad6f4;

extern "C" const float data_100586e4;

extern "C" const float data_100586e8;

extern "C" void fn_0221bd4c() {
    sentinel_record::initialize<&data_104ad6e8, &data_104ad6ec, &data_104ad6f0, &data_104ad6f4,
                                &data_100586e4, &data_100586e8>();
}
