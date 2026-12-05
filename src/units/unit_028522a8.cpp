#include "botw/sentinel_record.h"

extern "C" unsigned data_104e9584;

extern "C" float data_104e9588;

extern "C" float data_104e958c;

extern "C" unsigned data_104e9590;

extern "C" const float data_10146690;

extern "C" const float data_10146694;

extern "C" void fn_028522a8() {
    sentinel_record::initialize<&data_104e9584, &data_104e9588, &data_104e958c, &data_104e9590,
                                &data_10146690, &data_10146694>();
}
