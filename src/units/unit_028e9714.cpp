#include "botw/sentinel_record.h"

extern "C" unsigned data_104ef410;

extern "C" float data_104ef414;

extern "C" float data_104ef418;

extern "C" unsigned data_104ef41c;

extern "C" const float data_1015c214;

extern "C" const float data_1015c218;

extern "C" void fn_028e9714() {
    sentinel_record::initialize<&data_104ef410, &data_104ef414, &data_104ef418, &data_104ef41c,
                                &data_1015c214, &data_1015c218>();
}
