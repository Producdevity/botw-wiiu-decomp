#include "botw/sentinel_record.h"

extern "C" unsigned data_1054f81c;

extern "C" float data_1054f820;

extern "C" float data_1054f824;

extern "C" unsigned data_1054f828;

extern "C" const float data_102bb2cc;

extern "C" const float data_102bb2d0;

extern "C" void fn_033be55c() {
    sentinel_record::initialize<&data_1054f81c, &data_1054f820, &data_1054f824, &data_1054f828,
                                &data_102bb2cc, &data_102bb2d0>();
}
