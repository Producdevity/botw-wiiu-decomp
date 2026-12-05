#include "botw/sentinel_record.h"

extern "C" unsigned data_10580d4c;

extern "C" float data_10580d50;

extern "C" float data_10580d54;

extern "C" unsigned data_10580d58;

extern "C" const float data_10328008;

extern "C" const float data_1032800c;

extern "C" void fn_0385ad5c() {
    sentinel_record::initialize<&data_10580d4c, &data_10580d50, &data_10580d54, &data_10580d58,
                                &data_10328008, &data_1032800c>();
}
