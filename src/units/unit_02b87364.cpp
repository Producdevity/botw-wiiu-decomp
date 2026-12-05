#include "botw/sentinel_record.h"

extern "C" unsigned data_1050cef0;

extern "C" float data_1050cef4;

extern "C" float data_1050cef8;

extern "C" unsigned data_1050cefc;

extern "C" const float data_101b0fa0;

extern "C" const float data_101b0fa4;

extern "C" void fn_02b87364() {
    sentinel_record::initialize<&data_1050cef0, &data_1050cef4, &data_1050cef8, &data_1050cefc,
                                &data_101b0fa0, &data_101b0fa4>();
}
