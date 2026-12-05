#include "botw/sentinel_record.h"

extern "C" unsigned data_104e36a8;

extern "C" float data_104e36ac;

extern "C" float data_104e36b0;

extern "C" unsigned data_104e36b4;

extern "C" const float data_10128ed0;

extern "C" const float data_10128ed4;

extern "C" void fn_02769d68() {
    sentinel_record::initialize<&data_104e36a8, &data_104e36ac, &data_104e36b0, &data_104e36b4,
                                &data_10128ed0, &data_10128ed4>();
}
