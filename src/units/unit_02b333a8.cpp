#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad08;

extern "C" float data_1050ad0c;

extern "C" float data_1050ad10;

extern "C" unsigned data_1050ad14;

extern "C" const float data_101ace44;

extern "C" const float data_101ace48;

extern "C" void fn_02b333a8() {
    sentinel_record::initialize<&data_1050ad08, &data_1050ad0c, &data_1050ad10, &data_1050ad14,
                                &data_101ace44, &data_101ace48>();
}
