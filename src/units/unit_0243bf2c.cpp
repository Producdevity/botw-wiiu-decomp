#include "botw/sentinel_record.h"

extern "C" unsigned data_104c74e4;

extern "C" float data_104c74e8;

extern "C" float data_104c74ec;

extern "C" unsigned data_104c74f0;

extern "C" const float data_100b55c4;

extern "C" const float data_100b55c8;

extern "C" void fn_0243bf2c() {
    sentinel_record::initialize<&data_104c74e4, &data_104c74e8, &data_104c74ec, &data_104c74f0,
                                &data_100b55c4, &data_100b55c8>();
}
