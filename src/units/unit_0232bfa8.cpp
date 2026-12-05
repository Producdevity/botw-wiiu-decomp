#include "botw/sentinel_record.h"

extern "C" unsigned data_104b95ec;

extern "C" float data_104b95f0;

extern "C" float data_104b95f4;

extern "C" unsigned data_104b95f8;

extern "C" const float data_10086a0c;

extern "C" const float data_10086a10;

extern "C" void fn_0232bfa8() {
    sentinel_record::initialize<&data_104b95ec, &data_104b95f0, &data_104b95f4, &data_104b95f8,
                                &data_10086a0c, &data_10086a10>();
}
