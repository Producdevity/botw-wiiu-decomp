#include "botw/sentinel_record.h"

extern "C" unsigned data_104bbbb4;

extern "C" float data_104bbbb8;

extern "C" float data_104bbbbc;

extern "C" unsigned data_104bbbc0;

extern "C" const float data_1008f348;

extern "C" const float data_1008f34c;

extern "C" void fn_02360a00() {
    sentinel_record::initialize<&data_104bbbb4, &data_104bbbb8, &data_104bbbbc, &data_104bbbc0,
                                &data_1008f348, &data_1008f34c>();
}
