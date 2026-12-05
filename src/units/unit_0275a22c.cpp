#include "botw/sentinel_record.h"

extern "C" unsigned data_104e2af0;

extern "C" float data_104e2af4;

extern "C" float data_104e2af8;

extern "C" unsigned data_104e2afc;

extern "C" const float data_10125c04;

extern "C" const float data_10125c00;

extern "C" void fn_0275a22c() {
    sentinel_record::initialize<&data_104e2af0, &data_104e2af4, &data_104e2af8, &data_104e2afc,
                                &data_10125c04, &data_10125c00>();
}
