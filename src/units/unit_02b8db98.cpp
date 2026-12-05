#include "botw/sentinel_record.h"

extern "C" unsigned data_1050daac;

extern "C" float data_1050dab0;

extern "C" float data_1050dab4;

extern "C" unsigned data_1050dab8;

extern "C" const float data_101b200c;

extern "C" const float data_101b2010;

extern "C" void fn_02b8db98() {
    sentinel_record::initialize<&data_1050daac, &data_1050dab0, &data_1050dab4, &data_1050dab8,
                                &data_101b200c, &data_101b2010>();
}
