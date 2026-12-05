#include "botw/sentinel_record.h"

extern "C" unsigned data_1050aee8;

extern "C" float data_1050aeec;

extern "C" float data_1050aef0;

extern "C" unsigned data_1050aef4;

extern "C" const float data_101ad4e8;

extern "C" const float data_101ad4ec;

extern "C" void fn_02b36978() {
    sentinel_record::initialize<&data_1050aee8, &data_1050aeec, &data_1050aef0, &data_1050aef4,
                                &data_101ad4e8, &data_101ad4ec>();
}
