#include "botw/sentinel_record.h"

extern "C" unsigned data_104bfbb4;

extern "C" float data_104bfbb8;

extern "C" float data_104bfbbc;

extern "C" unsigned data_104bfbc0;

extern "C" const float data_1009c23c;

extern "C" const float data_1009c240;

extern "C" void fn_023a8cb4() {
    sentinel_record::initialize<&data_104bfbb4, &data_104bfbb8, &data_104bfbbc, &data_104bfbc0,
                                &data_1009c23c, &data_1009c240>();
}
