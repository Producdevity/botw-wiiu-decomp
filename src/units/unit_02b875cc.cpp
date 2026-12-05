#include "botw/sentinel_record.h"

extern "C" unsigned data_1050d050;

extern "C" float data_1050d054;

extern "C" float data_1050d058;

extern "C" unsigned data_1050d05c;

extern "C" const float data_101b101c;

extern "C" const float data_101b1020;

extern "C" void fn_02b875cc() {
    sentinel_record::initialize<&data_1050d050, &data_1050d054, &data_1050d058, &data_1050d05c,
                                &data_101b101c, &data_101b1020>();
}
