#include "botw/sentinel_record.h"

extern "C" unsigned data_104ac350;

extern "C" float data_104ac354;

extern "C" float data_104ac358;

extern "C" unsigned data_104ac35c;

extern "C" const float data_10051f0c;

extern "C" const float data_10051f10;

extern "C" void fn_022029c4() {
    sentinel_record::initialize<&data_104ac350, &data_104ac354, &data_104ac358, &data_104ac35c,
                                &data_10051f0c, &data_10051f10>();
}
