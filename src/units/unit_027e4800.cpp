#include "botw/sentinel_record.h"

extern "C" unsigned data_104e5a74;

extern "C" float data_104e5a78;

extern "C" float data_104e5a7c;

extern "C" unsigned data_104e5a80;

extern "C" const float data_10135fa4;

extern "C" const float data_10135fa8;

extern "C" void fn_027e4800() {
    sentinel_record::initialize<&data_104e5a74, &data_104e5a78, &data_104e5a7c, &data_104e5a80,
                                &data_10135fa4, &data_10135fa8>();
}
