#include "botw/sentinel_record.h"

extern "C" unsigned data_104e74cc;

extern "C" float data_104e74d0;

extern "C" float data_104e74d4;

extern "C" unsigned data_104e74d8;

extern "C" const float data_1013be64;

extern "C" const float data_1013be68;

extern "C" void fn_0280e784() {
    sentinel_record::initialize<&data_104e74cc, &data_104e74d0, &data_104e74d4, &data_104e74d8,
                                &data_1013be64, &data_1013be68>();
}
