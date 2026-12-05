#include "botw/sentinel_record.h"

extern "C" unsigned data_104de560;

extern "C" float data_104de564;

extern "C" float data_104de568;

extern "C" unsigned data_104de56c;

extern "C" const float data_101126dc;

extern "C" const float data_101126e0;

extern "C" void fn_026c9db8() {
    sentinel_record::initialize<&data_104de560, &data_104de564, &data_104de568, &data_104de56c,
                                &data_101126dc, &data_101126e0>();
}
