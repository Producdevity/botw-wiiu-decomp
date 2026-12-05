#include "botw/sentinel_record.h"

extern "C" unsigned data_104e1908;

extern "C" float data_104e190c;

extern "C" float data_104e1910;

extern "C" unsigned data_104e1914;

extern "C" const float data_1011ecb0;

extern "C" const float data_1011ecb4;

extern "C" void fn_0272b4e4() {
    sentinel_record::initialize<&data_104e1908, &data_104e190c, &data_104e1910, &data_104e1914,
                                &data_1011ecb0, &data_1011ecb4>();
}
