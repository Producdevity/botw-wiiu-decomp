#include "botw/sentinel_record.h"

extern "C" unsigned data_104e6314;

extern "C" float data_104e6318;

extern "C" float data_104e631c;

extern "C" unsigned data_104e6320;

extern "C" const float data_1013730c;

extern "C" const float data_10137310;

extern "C" void fn_027e9948() {
    sentinel_record::initialize<&data_104e6314, &data_104e6318, &data_104e631c, &data_104e6320,
                                &data_1013730c, &data_10137310>();
}
