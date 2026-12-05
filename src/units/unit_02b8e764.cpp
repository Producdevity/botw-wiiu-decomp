#include "botw/sentinel_record.h"

extern "C" unsigned data_1050db2c;

extern "C" float data_1050db30;

extern "C" float data_1050db34;

extern "C" unsigned data_1050db38;

extern "C" const float data_101b2528;

extern "C" const float data_101b252c;

extern "C" void fn_02b8e764() {
    sentinel_record::initialize<&data_1050db2c, &data_1050db30, &data_1050db34, &data_1050db38,
                                &data_101b2528, &data_101b252c>();
}
