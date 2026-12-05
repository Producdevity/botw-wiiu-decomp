#include "botw/sentinel_record.h"

extern "C" unsigned data_1050d73c;

extern "C" float data_1050d740;

extern "C" float data_1050d744;

extern "C" unsigned data_1050d748;

extern "C" const float data_101b1894;

extern "C" const float data_101b1898;

extern "C" void fn_02b8c0d0() {
    sentinel_record::initialize<&data_1050d73c, &data_1050d740, &data_1050d744, &data_1050d748,
                                &data_101b1894, &data_101b1898>();
}
