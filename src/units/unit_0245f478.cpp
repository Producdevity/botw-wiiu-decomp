#include "botw/sentinel_record.h"

extern "C" unsigned data_104c8be8;

extern "C" float data_104c8bec;

extern "C" float data_104c8bf0;

extern "C" unsigned data_104c8bf4;

extern "C" const float data_100bb928;

extern "C" const float data_100bb92c;

extern "C" void fn_0245f478() {
    sentinel_record::initialize<&data_104c8be8, &data_104c8bec, &data_104c8bf0, &data_104c8bf4,
                                &data_100bb928, &data_100bb92c>();
}
