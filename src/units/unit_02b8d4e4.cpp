#include "botw/sentinel_record.h"

extern "C" unsigned data_1050da44;

extern "C" float data_1050da48;

extern "C" float data_1050da4c;

extern "C" unsigned data_1050da50;

extern "C" const float data_101b1c04;

extern "C" const float data_101b1c08;

extern "C" void fn_02b8d4e4() {
    sentinel_record::initialize<&data_1050da44, &data_1050da48, &data_1050da4c, &data_1050da50,
                                &data_101b1c04, &data_101b1c08>();
}
