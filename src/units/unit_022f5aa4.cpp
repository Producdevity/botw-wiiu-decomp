#include "botw/sentinel_record.h"

extern "C" unsigned data_104b5e18;

extern "C" float data_104b5e1c;

extern "C" float data_104b5e20;

extern "C" unsigned data_104b5e24;

extern "C" const float data_1007c110;

extern "C" const float data_1007c114;

extern "C" void fn_022f5aa4() {
    sentinel_record::initialize<&data_104b5e18, &data_104b5e1c, &data_104b5e20, &data_104b5e24,
                                &data_1007c110, &data_1007c114>();
}
