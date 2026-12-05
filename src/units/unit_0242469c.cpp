#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6240;

extern "C" float data_104c6244;

extern "C" float data_104c6248;

extern "C" unsigned data_104c624c;

extern "C" const float data_100b11dc;

extern "C" const float data_100b11e0;

extern "C" void fn_0242469c() {
    sentinel_record::initialize<&data_104c6240, &data_104c6244, &data_104c6248, &data_104c624c,
                                &data_100b11dc, &data_100b11e0>();
}
