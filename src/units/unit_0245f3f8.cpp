#include "botw/sentinel_record.h"

extern "C" unsigned data_104c8bc8;

extern "C" float data_104c8bcc;

extern "C" float data_104c8bd0;

extern "C" unsigned data_104c8bd4;

extern "C" const float data_100bb858;

extern "C" const float data_100bb85c;

extern "C" void fn_0245f3f8() {
    sentinel_record::initialize<&data_104c8bc8, &data_104c8bcc, &data_104c8bd0, &data_104c8bd4,
                                &data_100bb858, &data_100bb85c>();
}
