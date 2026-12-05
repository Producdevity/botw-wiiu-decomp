#include "botw/sentinel_record.h"

extern "C" unsigned data_104e6190;

extern "C" float data_104e6194;

extern "C" float data_104e6198;

extern "C" unsigned data_104e619c;

extern "C" const float data_101370f8;

extern "C" const float data_101370fc;

extern "C" void fn_027e9324() {
    sentinel_record::initialize<&data_104e6190, &data_104e6194, &data_104e6198, &data_104e619c,
                                &data_101370f8, &data_101370fc>();
}
