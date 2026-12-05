#include "botw/sentinel_record.h"

extern "C" unsigned data_104c60c8;

extern "C" float data_104c60cc;

extern "C" float data_104c60d0;

extern "C" unsigned data_104c60d4;

extern "C" const float data_100afa50;

extern "C" const float data_100afa54;

extern "C" void fn_0241cf88() {
    sentinel_record::initialize<&data_104c60c8, &data_104c60cc, &data_104c60d0, &data_104c60d4,
                                &data_100afa50, &data_100afa54>();
}
