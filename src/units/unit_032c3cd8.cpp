#include "botw/sentinel_record.h"

extern "C" unsigned data_1054d24c;

extern "C" float data_1054d250;

extern "C" float data_1054d254;

extern "C" unsigned data_1054d258;

extern "C" const float data_102a77cc;

extern "C" const float data_102a77d0;

extern "C" void fn_032c3cd8() {
    sentinel_record::initialize<&data_1054d24c, &data_1054d250, &data_1054d254, &data_1054d258,
                                &data_102a77cc, &data_102a77d0>();
}
