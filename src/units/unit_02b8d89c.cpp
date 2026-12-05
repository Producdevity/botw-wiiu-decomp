#include "botw/sentinel_record.h"

extern "C" unsigned data_1050da74;

extern "C" float data_1050da78;

extern "C" float data_1050da7c;

extern "C" unsigned data_1050da80;

extern "C" const float data_101b1ea4;

extern "C" const float data_101b1ea8;

extern "C" void fn_02b8d89c() {
    sentinel_record::initialize<&data_1050da74, &data_1050da78, &data_1050da7c, &data_1050da80,
                                &data_101b1ea4, &data_101b1ea8>();
}
