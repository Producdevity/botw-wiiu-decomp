#include "botw/sentinel_record.h"

extern "C" unsigned data_104bf8b8;

extern "C" float data_104bf8bc;

extern "C" float data_104bf8c0;

extern "C" unsigned data_104bf8c4;

extern "C" const float data_1009b870;

extern "C" const float data_1009b874;

extern "C" void fn_023a6c08() {
    sentinel_record::initialize<&data_104bf8b8, &data_104bf8bc, &data_104bf8c0, &data_104bf8c4,
                                &data_1009b870, &data_1009b874>();
}
