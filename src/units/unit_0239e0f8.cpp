#include "botw/sentinel_record.h"

extern "C" unsigned data_104bf018;

extern "C" float data_104bf01c;

extern "C" float data_104bf020;

extern "C" unsigned data_104bf024;

extern "C" const float data_10099a28;

extern "C" const float data_10099a2c;

extern "C" void fn_0239e0f8() {
    sentinel_record::initialize<&data_104bf018, &data_104bf01c, &data_104bf020, &data_104bf024,
                                &data_10099a28, &data_10099a2c>();
}
