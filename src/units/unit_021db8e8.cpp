#include "botw/sentinel_record.h"

extern "C" unsigned data_104aa35c;

extern "C" float data_104aa360;

extern "C" float data_104aa364;

extern "C" unsigned data_104aa368;

extern "C" const float data_10048d78;

extern "C" const float data_10048d7c;

extern "C" void fn_021db8e8() {
    sentinel_record::initialize<&data_104aa35c, &data_104aa360, &data_104aa364, &data_104aa368,
                                &data_10048d78, &data_10048d7c>();
}
