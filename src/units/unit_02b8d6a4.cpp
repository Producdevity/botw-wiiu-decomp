#include "botw/sentinel_record.h"

extern "C" unsigned data_1050da54;

extern "C" float data_1050da58;

extern "C" float data_1050da5c;

extern "C" unsigned data_1050da60;

extern "C" const float data_101b1d3c;

extern "C" const float data_101b1d40;

extern "C" void fn_02b8d6a4() {
    sentinel_record::initialize<&data_1050da54, &data_1050da58, &data_1050da5c, &data_1050da60,
                                &data_101b1d3c, &data_101b1d40>();
}
