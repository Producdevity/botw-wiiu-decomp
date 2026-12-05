#include "botw/sentinel_record.h"

extern "C" unsigned data_1050da20;

extern "C" float data_1050da24;

extern "C" float data_1050da28;

extern "C" unsigned data_1050da2c;

extern "C" const float data_101b1ab4;

extern "C" const float data_101b1ab8;

extern "C" void fn_02b8d2cc() {
    sentinel_record::initialize<&data_1050da20, &data_1050da24, &data_1050da28, &data_1050da2c,
                                &data_101b1ab4, &data_101b1ab8>();
}
