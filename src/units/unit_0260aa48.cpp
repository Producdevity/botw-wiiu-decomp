#include "botw/sentinel_record.h"

extern "C" unsigned data_104d66f8;

extern "C" float data_104d66fc;

extern "C" float data_104d6700;

extern "C" unsigned data_104d6704;

extern "C" const float data_100f6298;

extern "C" const float data_100f629c;

extern "C" void fn_0260aa48() {
    sentinel_record::initialize<&data_104d66f8, &data_104d66fc, &data_104d6700, &data_104d6704,
                                &data_100f6298, &data_100f629c>();
}
