#include "botw/sentinel_record.h"

extern "C" unsigned data_104c7b94;

extern "C" float data_104c7b98;

extern "C" float data_104c7b9c;

extern "C" unsigned data_104c7ba0;

extern "C" const float data_100b7d2c;

extern "C" const float data_100b7d30;

extern "C" void fn_0244a1e0() {
    sentinel_record::initialize<&data_104c7b94, &data_104c7b98, &data_104c7b9c, &data_104c7ba0,
                                &data_100b7d2c, &data_100b7d30>();
}
