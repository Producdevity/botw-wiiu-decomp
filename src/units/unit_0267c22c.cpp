#include "botw/sentinel_record.h"

extern "C" unsigned data_104dc068;

extern "C" float data_104dc06c;

extern "C" float data_104dc070;

extern "C" unsigned data_104dc074;

extern "C" const float data_10107b28;

extern "C" const float data_10107b2c;

extern "C" void fn_0267c22c() {
    sentinel_record::initialize<&data_104dc068, &data_104dc06c, &data_104dc070, &data_104dc074,
                                &data_10107b28, &data_10107b2c>();
}
