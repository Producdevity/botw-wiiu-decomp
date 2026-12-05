#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad48;

extern "C" float data_1050ad4c;

extern "C" float data_1050ad50;

extern "C" unsigned data_1050ad54;

extern "C" const float data_101acf08;

extern "C" const float data_101acf0c;

extern "C" void fn_02b33c14() {
    sentinel_record::initialize<&data_1050ad48, &data_1050ad4c, &data_1050ad50, &data_1050ad54,
                                &data_101acf08, &data_101acf0c>();
}
