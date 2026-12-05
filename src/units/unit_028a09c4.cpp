#include "botw/sentinel_record.h"

extern "C" unsigned data_104ec9b8;

extern "C" float data_104ec9bc;

extern "C" float data_104ec9c0;

extern "C" unsigned data_104ec9c4;

extern "C" const float data_10152d44;

extern "C" const float data_10152d48;

extern "C" void fn_028a09c4() {
    sentinel_record::initialize<&data_104ec9b8, &data_104ec9bc, &data_104ec9c0, &data_104ec9c4,
                                &data_10152d44, &data_10152d48>();
}
