#include "botw/sentinel_record.h"

extern "C" unsigned data_104c4cf0;

extern "C" float data_104c4cf4;

extern "C" float data_104c4cf8;

extern "C" unsigned data_104c4cfc;

extern "C" const float data_100aa838;

extern "C" const float data_100aa83c;

extern "C" void fn_02402028() {
    sentinel_record::initialize<&data_104c4cf0, &data_104c4cf4, &data_104c4cf8, &data_104c4cfc,
                                &data_100aa838, &data_100aa83c>();
}
