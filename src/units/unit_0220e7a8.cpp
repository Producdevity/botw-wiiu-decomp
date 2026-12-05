#include "botw/sentinel_record.h"

extern "C" unsigned data_104acad0;

extern "C" float data_104acad4;

extern "C" float data_104acad8;

extern "C" unsigned data_104acadc;

extern "C" const float data_10054bd4;

extern "C" const float data_10054bd8;

extern "C" void fn_0220e7a8() {
    sentinel_record::initialize<&data_104acad0, &data_104acad4, &data_104acad8, &data_104acadc,
                                &data_10054bd4, &data_10054bd8>();
}
