#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af18;

extern "C" float data_1050af1c;

extern "C" float data_1050af20;

extern "C" unsigned data_1050af24;

extern "C" const float data_101ad560;

extern "C" const float data_101ad564;

extern "C" void fn_02b36e5c() {
    sentinel_record::initialize<&data_1050af18, &data_1050af1c, &data_1050af20, &data_1050af24,
                                &data_101ad560, &data_101ad564>();
}
