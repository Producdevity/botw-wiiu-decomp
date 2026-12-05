#include "botw/sentinel_record.h"

extern "C" unsigned data_1050d39c;

extern "C" float data_1050d3a0;

extern "C" float data_1050d3a4;

extern "C" unsigned data_1050d3a8;

extern "C" const float data_101b148c;

extern "C" const float data_101b1490;

extern "C" void fn_02b8a720() {
    sentinel_record::initialize<&data_1050d39c, &data_1050d3a0, &data_1050d3a4, &data_1050d3a8,
                                &data_101b148c, &data_101b1490>();
}
