#include "botw/sentinel_record.h"

extern "C" unsigned data_104dc0b0;

extern "C" float data_104dc0b4;

extern "C" float data_104dc0b8;

extern "C" unsigned data_104dc0bc;

extern "C" const float data_10107cd0;

extern "C" const float data_10107cd4;

extern "C" void fn_0267c518() {
    sentinel_record::initialize<&data_104dc0b0, &data_104dc0b4, &data_104dc0b8, &data_104dc0bc,
                                &data_10107cd0, &data_10107cd4>();
}
