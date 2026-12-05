#include "botw/sentinel_record.h"

extern "C" unsigned data_104a6248;

extern "C" float data_104a624c;

extern "C" float data_104a6250;

extern "C" unsigned data_104a6254;

extern "C" const float data_1003a180;

extern "C" const float data_1003a17c;

extern "C" void fn_0218bcc0() {
    sentinel_record::initialize<&data_104a6248, &data_104a624c, &data_104a6250, &data_104a6254,
                                &data_1003a180, &data_1003a17c>();
}
