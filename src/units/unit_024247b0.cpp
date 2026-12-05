#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6284;

extern "C" float data_104c6288;

extern "C" float data_104c628c;

extern "C" unsigned data_104c6290;

extern "C" const float data_100b12d4;

extern "C" const float data_100b12d8;

extern "C" void fn_024247b0() {
    sentinel_record::initialize<&data_104c6284, &data_104c6288, &data_104c628c, &data_104c6290,
                                &data_100b12d4, &data_100b12d8>();
}
