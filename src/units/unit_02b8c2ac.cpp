#include "botw/sentinel_record.h"

extern "C" unsigned data_1050d74c;

extern "C" float data_1050d750;

extern "C" float data_1050d754;

extern "C" unsigned data_1050d758;

extern "C" const float data_101b18d4;

extern "C" const float data_101b18d8;

extern "C" void fn_02b8c2ac() {
    sentinel_record::initialize<&data_1050d74c, &data_1050d750, &data_1050d754, &data_1050d758,
                                &data_101b18d4, &data_101b18d8>();
}
