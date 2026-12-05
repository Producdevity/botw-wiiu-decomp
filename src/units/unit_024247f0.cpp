#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6294;

extern "C" float data_104c6298;

extern "C" float data_104c629c;

extern "C" unsigned data_104c62a0;

extern "C" const float data_100b130c;

extern "C" const float data_100b1310;

extern "C" void fn_024247f0() {
    sentinel_record::initialize<&data_104c6294, &data_104c6298, &data_104c629c, &data_104c62a0,
                                &data_100b130c, &data_100b1310>();
}
