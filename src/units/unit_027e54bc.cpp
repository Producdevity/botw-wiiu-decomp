#include "botw/sentinel_record.h"

extern "C" unsigned data_104e5a94;

extern "C" float data_104e5a98;

extern "C" float data_104e5a9c;

extern "C" unsigned data_104e5aa0;

extern "C" const float data_101361a4;

extern "C" const float data_101361a8;

extern "C" void fn_027e54bc() {
    sentinel_record::initialize<&data_104e5a94, &data_104e5a98, &data_104e5a9c, &data_104e5aa0,
                                &data_101361a4, &data_101361a8>();
}
