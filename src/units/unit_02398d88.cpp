#include "botw/sentinel_record.h"

extern "C" unsigned data_104bec94;

extern "C" float data_104bec98;

extern "C" float data_104bec9c;

extern "C" unsigned data_104beca0;

extern "C" const float data_10098630;

extern "C" const float data_10098634;

extern "C" void fn_02398d88() {
    sentinel_record::initialize<&data_104bec94, &data_104bec98, &data_104bec9c, &data_104beca0,
                                &data_10098630, &data_10098634>();
}
