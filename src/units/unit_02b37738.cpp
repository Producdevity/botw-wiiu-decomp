#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af68;

extern "C" float data_1050af6c;

extern "C" float data_1050af70;

extern "C" unsigned data_1050af74;

extern "C" const float data_101ad668;

extern "C" const float data_101ad66c;

extern "C" void fn_02b37738() {
    sentinel_record::initialize<&data_1050af68, &data_1050af6c, &data_1050af70, &data_1050af74,
                                &data_101ad668, &data_101ad66c>();
}
