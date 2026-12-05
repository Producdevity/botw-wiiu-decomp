#include "botw/sentinel_record.h"

extern "C" unsigned data_1049e70c;

extern "C" float data_1049e710;

extern "C" float data_1049e714;

extern "C" unsigned data_1049e718;

extern "C" const float data_1001c47c;

extern "C" const float data_1001c480;

extern "C" void fn_020dfd00() {
    sentinel_record::initialize<&data_1049e70c, &data_1049e710, &data_1049e714, &data_1049e718,
                                &data_1001c47c, &data_1001c480>();
}
