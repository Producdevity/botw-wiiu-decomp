#include "botw/sentinel_record.h"

extern "C" unsigned data_105564b0;

extern "C" float data_105564b4;

extern "C" float data_105564b8;

extern "C" unsigned data_105564bc;

extern "C" const float data_102e3cf8;

extern "C" const float data_102e3cfc;

extern "C" void fn_0357325c() {
    sentinel_record::initialize<&data_105564b0, &data_105564b4, &data_105564b8, &data_105564bc,
                                &data_102e3cf8, &data_102e3cfc>();
}
