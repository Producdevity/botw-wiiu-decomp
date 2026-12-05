#include "botw/sentinel_record.h"

extern "C" unsigned data_104f4fc4;

extern "C" float data_104f4fc8;

extern "C" float data_104f4fcc;

extern "C" unsigned data_104f4fd0;

extern "C" const float data_10175d18;

extern "C" const float data_10175d1c;

extern "C" void fn_02993d8c() {
    sentinel_record::initialize<&data_104f4fc4, &data_104f4fc8, &data_104f4fcc, &data_104f4fd0,
                                &data_10175d18, &data_10175d1c>();
}
