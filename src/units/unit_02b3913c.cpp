#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b058;

extern "C" float data_1050b05c;

extern "C" float data_1050b060;

extern "C" unsigned data_1050b064;

extern "C" const float data_101ad8b0;

extern "C" const float data_101ad8b4;

extern "C" void fn_02b3913c() {
    sentinel_record::initialize<&data_1050b058, &data_1050b05c, &data_1050b060, &data_1050b064,
                                &data_101ad8b0, &data_101ad8b4>();
}
