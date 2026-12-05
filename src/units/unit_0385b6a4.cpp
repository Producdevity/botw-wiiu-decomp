#include "botw/sentinel_record.h"

extern "C" unsigned data_10580d5c;

extern "C" float data_10580d60;

extern "C" float data_10580d64;

extern "C" unsigned data_10580d68;

extern "C" const float data_10328068;

extern "C" const float data_1032806c;

extern "C" void fn_0385b6a4() {
    sentinel_record::initialize<&data_10580d5c, &data_10580d60, &data_10580d64, &data_10580d68,
                                &data_10328068, &data_1032806c>();
}
