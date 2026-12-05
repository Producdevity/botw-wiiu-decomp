#include "botw/sentinel_record.h"

extern "C" unsigned data_1049d14c;

extern "C" float data_1049d150;

extern "C" float data_1049d154;

extern "C" unsigned data_1049d158;

extern "C" const float data_10015358;

extern "C" const float data_1001535c;

extern "C" void fn_020b4fa4() {
    sentinel_record::initialize<&data_1049d14c, &data_1049d150, &data_1049d154, &data_1049d158,
                                &data_10015358, &data_1001535c>();
}
