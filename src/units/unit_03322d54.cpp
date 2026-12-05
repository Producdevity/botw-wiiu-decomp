#include "botw/sentinel_record.h"

extern "C" unsigned data_1054df2c;

extern "C" float data_1054df30;

extern "C" float data_1054df34;

extern "C" unsigned data_1054df38;

extern "C" const float data_102b0470;

extern "C" const float data_102b0474;

extern "C" void fn_03322d54() {
    sentinel_record::initialize<&data_1054df2c, &data_1054df30, &data_1054df34, &data_1054df38,
                                &data_102b0470, &data_102b0474>();
}
