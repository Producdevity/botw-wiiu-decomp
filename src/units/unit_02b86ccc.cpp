#include "botw/sentinel_record.h"

extern "C" unsigned data_1050cd7c;

extern "C" float data_1050cd80;

extern "C" float data_1050cd84;

extern "C" unsigned data_1050cd88;

extern "C" const float data_101b0ea8;

extern "C" const float data_101b0eac;

extern "C" void fn_02b86ccc() {
    sentinel_record::initialize<&data_1050cd7c, &data_1050cd80, &data_1050cd84, &data_1050cd88,
                                &data_101b0ea8, &data_101b0eac>();
}
