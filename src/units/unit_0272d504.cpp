#include "botw/sentinel_record.h"

extern "C" unsigned data_104e1960;

extern "C" float data_104e1964;

extern "C" float data_104e1968;

extern "C" unsigned data_104e196c;

extern "C" const float data_1011f33c;

extern "C" const float data_1011f340;

extern "C" void fn_0272d504() {
    sentinel_record::initialize<&data_104e1960, &data_104e1964, &data_104e1968, &data_104e196c,
                                &data_1011f33c, &data_1011f340>();
}
