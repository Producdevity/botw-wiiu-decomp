#include "botw/sentinel_record.h"

extern "C" unsigned data_104c687c;

extern "C" float data_104c6880;

extern "C" float data_104c6884;

extern "C" unsigned data_104c6888;

extern "C" const float data_100b2cc8;

extern "C" const float data_100b2ccc;

extern "C" void fn_0242b758() {
    sentinel_record::initialize<&data_104c687c, &data_104c6880, &data_104c6884, &data_104c6888,
                                &data_100b2cc8, &data_100b2ccc>();
}
