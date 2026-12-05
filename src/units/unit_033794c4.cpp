#include "botw/sentinel_record.h"

extern "C" unsigned data_1054f5b0;

extern "C" float data_1054f5b4;

extern "C" float data_1054f5b8;

extern "C" unsigned data_1054f5bc;

extern "C" const float data_102b6f88;

extern "C" const float data_102b6f8c;

extern "C" void fn_033794c4() {
    sentinel_record::initialize<&data_1054f5b0, &data_1054f5b4, &data_1054f5b8, &data_1054f5bc,
                                &data_102b6f88, &data_102b6f8c>();
}
