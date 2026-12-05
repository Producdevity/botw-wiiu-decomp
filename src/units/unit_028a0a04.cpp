#include "botw/sentinel_record.h"

extern "C" unsigned data_104ec9c8;

extern "C" float data_104ec9cc;

extern "C" float data_104ec9d0;

extern "C" unsigned data_104ec9d4;

extern "C" const float data_10152de4;

extern "C" const float data_10152de8;

extern "C" void fn_028a0a04() {
    sentinel_record::initialize<&data_104ec9c8, &data_104ec9cc, &data_104ec9d0, &data_104ec9d4,
                                &data_10152de4, &data_10152de8>();
}
