#include "botw/sentinel_record.h"

extern "C" unsigned data_104a9874;

extern "C" float data_104a9878;

extern "C" float data_104a987c;

extern "C" unsigned data_104a9880;

extern "C" const float data_100436b8;

extern "C" const float data_100436bc;

extern "C" void fn_021c2c44() {
    sentinel_record::initialize<&data_104a9874, &data_104a9878, &data_104a987c, &data_104a9880,
                                &data_100436b8, &data_100436bc>();
}
