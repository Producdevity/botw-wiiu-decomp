#include "botw/sentinel_record.h"

extern "C" unsigned data_1054b298;

extern "C" float data_1054b29c;

extern "C" float data_1054b2a0;

extern "C" unsigned data_1054b2a4;

extern "C" const float data_10283f08;

extern "C" const float data_10283f0c;

extern "C" void fn_0312592c() {
    sentinel_record::initialize<&data_1054b298, &data_1054b29c, &data_1054b2a0, &data_1054b2a4,
                                &data_10283f08, &data_10283f0c>();
}
