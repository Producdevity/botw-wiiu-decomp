#include "botw/sentinel_record.h"

extern "C" unsigned data_1049eaec;

extern "C" float data_1049eaf0;

extern "C" float data_1049eaf4;

extern "C" unsigned data_1049eaf8;

extern "C" const float data_1001d9d4;

extern "C" const float data_1001d9d8;

extern "C" void fn_020ed030() {
    sentinel_record::initialize<&data_1049eaec, &data_1049eaf0, &data_1049eaf4, &data_1049eaf8,
                                &data_1001d9d4, &data_1001d9d8>();
}
