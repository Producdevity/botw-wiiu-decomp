#include "botw/sentinel_record.h"

extern "C" unsigned data_104e36cc;

extern "C" float data_104e36d0;

extern "C" float data_104e36d4;

extern "C" unsigned data_104e36d8;

extern "C" const float data_10128f50;

extern "C" const float data_10128f54;

extern "C" void fn_02769dfc() {
    sentinel_record::initialize<&data_104e36cc, &data_104e36d0, &data_104e36d4, &data_104e36d8,
                                &data_10128f50, &data_10128f54>();
}
