#include "botw/sentinel_record.h"

extern "C" unsigned data_104b61d4;

extern "C" float data_104b61d8;

extern "C" float data_104b61dc;

extern "C" unsigned data_104b61e0;

extern "C" const float data_1007db18;

extern "C" const float data_1007db1c;

extern "C" void fn_022ff244() {
    sentinel_record::initialize<&data_104b61d4, &data_104b61d8, &data_104b61dc, &data_104b61e0,
                                &data_1007db18, &data_1007db1c>();
}
