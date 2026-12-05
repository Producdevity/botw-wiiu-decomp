#include "botw/sentinel_record.h"

extern "C" unsigned data_1049b5f0;

extern "C" float data_1049b5f4;

extern "C" float data_1049b5f8;

extern "C" unsigned data_1049b5fc;

extern "C" const float data_1000d020;

extern "C" const float data_1000d024;

extern "C" void fn_02076a00() {
    sentinel_record::initialize<&data_1049b5f0, &data_1049b5f4, &data_1049b5f8, &data_1049b5fc,
                                &data_1000d020, &data_1000d024>();
}
