#include "botw/sentinel_record.h"

extern "C" unsigned data_104d8128;

extern "C" float data_104d812c;

extern "C" float data_104d8130;

extern "C" unsigned data_104d8134;

extern "C" const float data_100fc748;

extern "C" const float data_100fc74c;

extern "C" void fn_02636b18() {
    sentinel_record::initialize<&data_104d8128, &data_104d812c, &data_104d8130, &data_104d8134,
                                &data_100fc748, &data_100fc74c>();
}
