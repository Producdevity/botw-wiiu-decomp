#include "botw/sentinel_record.h"

extern "C" unsigned data_104f3ae8;

extern "C" float data_104f3aec;

extern "C" float data_104f3af0;

extern "C" unsigned data_104f3af4;

extern "C" const float data_10170304;

extern "C" const float data_10170308;

extern "C" void fn_0296b8c8() {
    sentinel_record::initialize<&data_104f3ae8, &data_104f3aec, &data_104f3af0, &data_104f3af4,
                                &data_10170304, &data_10170308>();
}
