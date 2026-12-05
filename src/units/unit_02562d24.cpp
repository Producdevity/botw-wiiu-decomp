#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0d6c;

extern "C" float data_104d0d70;

extern "C" float data_104d0d74;

extern "C" unsigned data_104d0d78;

extern "C" const float data_100e0650;

extern "C" const float data_100e0654;

extern "C" void fn_02562d24() {
    sentinel_record::initialize<&data_104d0d6c, &data_104d0d70, &data_104d0d74, &data_104d0d78,
                                &data_100e0650, &data_100e0654>();
}
