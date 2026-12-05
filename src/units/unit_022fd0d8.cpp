#include "botw/sentinel_record.h"

extern "C" unsigned data_104b618c;

extern "C" float data_104b6190;

extern "C" float data_104b6194;

extern "C" unsigned data_104b6198;

extern "C" const float data_1007d6e8;

extern "C" const float data_1007d6ec;

extern "C" void fn_022fd0d8() {
    sentinel_record::initialize<&data_104b618c, &data_104b6190, &data_104b6194, &data_104b6198,
                                &data_1007d6e8, &data_1007d6ec>();
}
