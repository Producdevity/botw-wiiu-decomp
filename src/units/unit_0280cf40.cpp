#include "botw/sentinel_record.h"

extern "C" unsigned data_104e74ac;

extern "C" float data_104e74b0;

extern "C" float data_104e74b4;

extern "C" unsigned data_104e74b8;

extern "C" const float data_1013bb88;

extern "C" const float data_1013bb8c;

extern "C" void fn_0280cf40() {
    sentinel_record::initialize<&data_104e74ac, &data_104e74b0, &data_104e74b4, &data_104e74b8,
                                &data_1013bb88, &data_1013bb8c>();
}
