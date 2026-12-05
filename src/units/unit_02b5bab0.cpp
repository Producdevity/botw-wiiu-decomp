#include "botw/sentinel_record.h"

extern "C" unsigned data_1050c32c;

extern "C" float data_1050c330;

extern "C" float data_1050c334;

extern "C" unsigned data_1050c338;

extern "C" const float data_101af978;

extern "C" const float data_101af97c;

extern "C" void fn_02b5bab0() {
    sentinel_record::initialize<&data_1050c32c, &data_1050c330, &data_1050c334, &data_1050c338,
                                &data_101af978, &data_101af97c>();
}
