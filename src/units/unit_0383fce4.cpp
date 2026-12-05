#include "botw/sentinel_record.h"

extern "C" unsigned data_10580c90;

extern "C" float data_10580c94;

extern "C" float data_10580c98;

extern "C" unsigned data_10580c9c;

extern "C" const float data_10325a94;

extern "C" const float data_10325a98;

extern "C" void fn_0383fce4() {
    sentinel_record::initialize<&data_10580c90, &data_10580c94, &data_10580c98, &data_10580c9c,
                                &data_10325a94, &data_10325a98>();
}
