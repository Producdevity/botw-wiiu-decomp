#include "botw/sentinel_record.h"

extern "C" unsigned data_1049f6b0;

extern "C" float data_1049f6b4;

extern "C" float data_1049f6b8;

extern "C" unsigned data_1049f6bc;

extern "C" const float data_1002236c;

extern "C" const float data_10022370;

extern "C" void fn_02107550() {
    sentinel_record::initialize<&data_1049f6b0, &data_1049f6b4, &data_1049f6b8, &data_1049f6bc,
                                &data_1002236c, &data_10022370>();
}
