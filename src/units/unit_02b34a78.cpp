#include "botw/sentinel_record.h"

extern "C" unsigned data_1050addc;

extern "C" float data_1050ade0;

extern "C" float data_1050ade4;

extern "C" unsigned data_1050ade8;

extern "C" const float data_101ad0b0;

extern "C" const float data_101ad0b4;

extern "C" void fn_02b34a78() {
    sentinel_record::initialize<&data_1050addc, &data_1050ade0, &data_1050ade4, &data_1050ade8,
                                &data_101ad0b0, &data_101ad0b4>();
}
