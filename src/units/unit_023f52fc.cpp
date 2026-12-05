#include "botw/sentinel_record.h"

extern "C" unsigned data_104c4458;

extern "C" float data_104c445c;

extern "C" float data_104c4460;

extern "C" unsigned data_104c4464;

extern "C" const float data_100a8aec;

extern "C" const float data_100a8af0;

extern "C" void fn_023f52fc() {
    sentinel_record::initialize<&data_104c4458, &data_104c445c, &data_104c4460, &data_104c4464,
                                &data_100a8aec, &data_100a8af0>();
}
