#include "botw/sentinel_record.h"

extern "C" unsigned data_104b2370;

extern "C" float data_104b2374;

extern "C" float data_104b2378;

extern "C" unsigned data_104b237c;

extern "C" const float data_1006a8c4;

extern "C" const float data_1006a8c8;

extern "C" void fn_02279ff8() {
    sentinel_record::initialize<&data_104b2370, &data_104b2374, &data_104b2378, &data_104b237c,
                                &data_1006a8c4, &data_1006a8c8>();
}
