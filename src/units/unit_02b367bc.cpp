#include "botw/sentinel_record.h"

extern "C" unsigned data_1050aed8;

extern "C" float data_1050aedc;

extern "C" float data_1050aee0;

extern "C" unsigned data_1050aee4;

extern "C" const float data_101ad4c0;

extern "C" const float data_101ad4c4;

extern "C" void fn_02b367bc() {
    sentinel_record::initialize<&data_1050aed8, &data_1050aedc, &data_1050aee0, &data_1050aee4,
                                &data_101ad4c0, &data_101ad4c4>();
}
