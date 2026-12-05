#include "botw/sentinel_record.h"

extern "C" unsigned data_104cba10;

extern "C" float data_104cba14;

extern "C" float data_104cba18;

extern "C" unsigned data_104cba1c;

extern "C" const float data_100c89cc;

extern "C" const float data_100c89d0;

extern "C" void fn_024ca164() {
    sentinel_record::initialize<&data_104cba10, &data_104cba14, &data_104cba18, &data_104cba1c,
                                &data_100c89cc, &data_100c89d0>();
}
