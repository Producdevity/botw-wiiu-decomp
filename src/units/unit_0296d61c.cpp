#include "botw/sentinel_record.h"

extern "C" unsigned data_104f3b34;

extern "C" float data_104f3b38;

extern "C" float data_104f3b3c;

extern "C" unsigned data_104f3b40;

extern "C" const float data_101708fc;

extern "C" const float data_10170900;

extern "C" void fn_0296d61c() {
    sentinel_record::initialize<&data_104f3b34, &data_104f3b38, &data_104f3b3c, &data_104f3b40,
                                &data_101708fc, &data_10170900>();
}
