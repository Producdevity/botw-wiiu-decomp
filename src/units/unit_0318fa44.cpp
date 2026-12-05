#include "botw/sentinel_record.h"

extern "C" unsigned data_1054ba5c;

extern "C" float data_1054ba60;

extern "C" float data_1054ba64;

extern "C" unsigned data_1054ba68;

extern "C" const float data_1028bf50;

extern "C" const float data_1028bf54;

extern "C" void fn_0318fa44() {
    sentinel_record::initialize<&data_1054ba5c, &data_1054ba60, &data_1054ba64, &data_1054ba68,
                                &data_1028bf50, &data_1028bf54>();
}
