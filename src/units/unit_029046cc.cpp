#include "botw/sentinel_record.h"

extern "C" unsigned data_104f01f0;

extern "C" float data_104f01f4;

extern "C" float data_104f01f8;

extern "C" unsigned data_104f01fc;

extern "C" const float data_101603fc;

extern "C" const float data_10160400;

extern "C" void fn_029046cc() {
    sentinel_record::initialize<&data_104f01f0, &data_104f01f4, &data_104f01f8, &data_104f01fc,
                                &data_101603fc, &data_10160400>();
}
