#include "botw/sentinel_record.h"

extern "C" unsigned data_104a2168;

extern "C" float data_104a216c;

extern "C" float data_104a2170;

extern "C" unsigned data_104a2174;

extern "C" const float data_1002d8b8;

extern "C" const float data_1002d8bc;

extern "C" void fn_0214acf4() {
    sentinel_record::initialize<&data_104a2168, &data_104a216c, &data_104a2170, &data_104a2174,
                                &data_1002d8b8, &data_1002d8bc>();
}
