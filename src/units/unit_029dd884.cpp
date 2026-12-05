#include "botw/sentinel_record.h"

extern "C" unsigned data_104fa6c0;

extern "C" float data_104fa6c4;

extern "C" float data_104fa6c8;

extern "C" unsigned data_104fa6cc;

extern "C" const float data_10182f08;

extern "C" const float data_10182f0c;

extern "C" void fn_029dd884() {
    sentinel_record::initialize<&data_104fa6c0, &data_104fa6c4, &data_104fa6c8, &data_104fa6cc,
                                &data_10182f08, &data_10182f0c>();
}
