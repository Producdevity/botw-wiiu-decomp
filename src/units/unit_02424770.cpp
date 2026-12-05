#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6274;

extern "C" float data_104c6278;

extern "C" float data_104c627c;

extern "C" unsigned data_104c6280;

extern "C" const float data_100b1298;

extern "C" const float data_100b129c;

extern "C" void fn_02424770() {
    sentinel_record::initialize<&data_104c6274, &data_104c6278, &data_104c627c, &data_104c6280,
                                &data_100b1298, &data_100b129c>();
}
