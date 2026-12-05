#include "botw/sentinel_record.h"

extern "C" unsigned data_104f2308;

extern "C" float data_104f230c;

extern "C" float data_104f2310;

extern "C" unsigned data_104f2314;

extern "C" const float data_1016a0b8;

extern "C" const float data_1016a0bc;

extern "C" void fn_0293457c() {
    sentinel_record::initialize<&data_104f2308, &data_104f230c, &data_104f2310, &data_104f2314,
                                &data_1016a0b8, &data_1016a0bc>();
}
