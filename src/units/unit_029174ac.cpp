#include "botw/sentinel_record.h"

extern "C" unsigned data_104f0f78;

extern "C" float data_104f0f7c;

extern "C" float data_104f0f80;

extern "C" unsigned data_104f0f84;

extern "C" const float data_10164190;

extern "C" const float data_10164194;

extern "C" void fn_029174ac() {
    sentinel_record::initialize<&data_104f0f78, &data_104f0f7c, &data_104f0f80, &data_104f0f84,
                                &data_10164190, &data_10164194>();
}
