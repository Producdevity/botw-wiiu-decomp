#include "botw/sentinel_record.h"

extern "C" unsigned data_104b9b80;

extern "C" float data_104b9b84;

extern "C" float data_104b9b88;

extern "C" unsigned data_104b9b8c;

extern "C" const float data_10089fd8;

extern "C" const float data_10089fdc;

extern "C" void fn_0234241c() {
    sentinel_record::initialize<&data_104b9b80, &data_104b9b84, &data_104b9b88, &data_104b9b8c,
                                &data_10089fd8, &data_10089fdc>();
}
