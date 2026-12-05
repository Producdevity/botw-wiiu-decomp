#include "botw/sentinel_record.h"

extern "C" unsigned data_104c8bf8;

extern "C" float data_104c8bfc;

extern "C" float data_104c8c00;

extern "C" unsigned data_104c8c04;

extern "C" const float data_100bb990;

extern "C" const float data_100bb994;

extern "C" void fn_0245f4b8() {
    sentinel_record::initialize<&data_104c8bf8, &data_104c8bfc, &data_104c8c00, &data_104c8c04,
                                &data_100bb990, &data_100bb994>();
}
