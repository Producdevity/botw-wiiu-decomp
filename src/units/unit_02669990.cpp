#include "botw/sentinel_record.h"

extern "C" unsigned data_104da87c;

extern "C" float data_104da880;

extern "C" float data_104da884;

extern "C" unsigned data_104da888;

extern "C" const float data_10104700;

extern "C" const float data_10104704;

extern "C" void fn_02669990() {
    sentinel_record::initialize<&data_104da87c, &data_104da880, &data_104da884, &data_104da888,
                                &data_10104700, &data_10104704>();
}
