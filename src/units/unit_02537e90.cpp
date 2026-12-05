#include "botw/sentinel_record.h"

extern "C" unsigned data_104cfb60;

extern "C" float data_104cfb64;

extern "C" float data_104cfb68;

extern "C" unsigned data_104cfb6c;

extern "C" const float data_100d8850;

extern "C" const float data_100d8854;

extern "C" void fn_02537e90() {
    sentinel_record::initialize<&data_104cfb60, &data_104cfb64, &data_104cfb68, &data_104cfb6c,
                                &data_100d8850, &data_100d8854>();
}
