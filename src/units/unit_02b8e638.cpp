#include "botw/sentinel_record.h"

extern "C" unsigned data_1050db1c;

extern "C" float data_1050db20;

extern "C" float data_1050db24;

extern "C" unsigned data_1050db28;

extern "C" const float data_101b24a0;

extern "C" const float data_101b24a4;

extern "C" void fn_02b8e638() {
    sentinel_record::initialize<&data_1050db1c, &data_1050db20, &data_1050db24, &data_1050db28,
                                &data_101b24a0, &data_101b24a4>();
}
