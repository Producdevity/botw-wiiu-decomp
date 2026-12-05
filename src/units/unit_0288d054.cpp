#include "botw/sentinel_record.h"

extern "C" unsigned data_104ebff8;

extern "C" float data_104ebffc;

extern "C" float data_104ec000;

extern "C" unsigned data_104ec004;

extern "C" const float data_1014eba0;

extern "C" const float data_1014eba4;

extern "C" void fn_0288d054() {
    sentinel_record::initialize<&data_104ebff8, &data_104ebffc, &data_104ec000, &data_104ec004,
                                &data_1014eba0, &data_1014eba4>();
}
