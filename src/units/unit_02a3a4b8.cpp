#include "botw/sentinel_record.h"

extern "C" unsigned data_10503258;

extern "C" float data_1050325c;

extern "C" float data_10503260;

extern "C" unsigned data_10503264;

extern "C" const float data_10188d98;

extern "C" const float data_10188d8c;

extern "C" void fn_02a3a4b8() {
    sentinel_record::initialize<&data_10503258, &data_1050325c, &data_10503260, &data_10503264,
                                &data_10188d98, &data_10188d8c>();
}
