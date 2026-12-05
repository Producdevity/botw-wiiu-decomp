#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6250;

extern "C" float data_104c6254;

extern "C" float data_104c6258;

extern "C" unsigned data_104c625c;

extern "C" const float data_100b1214;

extern "C" const float data_100b1218;

extern "C" void fn_024246dc() {
    sentinel_record::initialize<&data_104c6250, &data_104c6254, &data_104c6258, &data_104c625c,
                                &data_100b1214, &data_100b1218>();
}
