#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ae50;

extern "C" float data_1050ae54;

extern "C" float data_1050ae58;

extern "C" unsigned data_1050ae5c;

extern "C" const float data_101ad3a0;

extern "C" const float data_101ad3a4;

extern "C" void fn_02b35eb8() {
    sentinel_record::initialize<&data_1050ae50, &data_1050ae54, &data_1050ae58, &data_1050ae5c,
                                &data_101ad3a0, &data_101ad3a4>();
}
