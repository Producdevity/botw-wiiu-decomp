#include "botw/sentinel_record.h"

extern "C" unsigned data_104ae0c8;

extern "C" float data_104ae0cc;

extern "C" float data_104ae0d0;

extern "C" unsigned data_104ae0d4;

extern "C" const float data_1005af10;

extern "C" const float data_1005af14;

extern "C" void fn_0222641c() {
    sentinel_record::initialize<&data_104ae0c8, &data_104ae0cc, &data_104ae0d0, &data_104ae0d4,
                                &data_1005af10, &data_1005af14>();
}
