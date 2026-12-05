#include "botw/sentinel_record.h"

extern "C" unsigned data_104e6348;

extern "C" float data_104e634c;

extern "C" float data_104e6350;

extern "C" unsigned data_104e6354;

extern "C" const float data_10137524;

extern "C" const float data_10137528;

extern "C" void fn_027ea010() {
    sentinel_record::initialize<&data_104e6348, &data_104e634c, &data_104e6350, &data_104e6354,
                                &data_10137524, &data_10137528>();
}
