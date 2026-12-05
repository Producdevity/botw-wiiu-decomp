#include "botw/sentinel_record.h"

extern "C" unsigned data_104c0b20;

extern "C" float data_104c0b24;

extern "C" float data_104c0b28;

extern "C" unsigned data_104c0b2c;

extern "C" const float data_1009f480;

extern "C" const float data_1009f484;

extern "C" void fn_023b90f8() {
    sentinel_record::initialize<&data_104c0b20, &data_104c0b24, &data_104c0b28, &data_104c0b2c,
                                &data_1009f480, &data_1009f484>();
}
