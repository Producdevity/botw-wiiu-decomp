#include "botw/sentinel_record.h"

extern "C" unsigned data_104c60d8;

extern "C" float data_104c60dc;

extern "C" float data_104c60e0;

extern "C" unsigned data_104c60e4;

extern "C" const float data_100afa88;

extern "C" const float data_100afa8c;

extern "C" void fn_0241cfc8() {
    sentinel_record::initialize<&data_104c60d8, &data_104c60dc, &data_104c60e0, &data_104c60e4,
                                &data_100afa88, &data_100afa8c>();
}
