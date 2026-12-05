#include "botw/sentinel_record.h"

extern "C" unsigned data_104c787c;

extern "C" float data_104c7880;

extern "C" float data_104c7884;

extern "C" unsigned data_104c7888;

extern "C" const float data_100b6b14;

extern "C" const float data_100b6b18;

extern "C" void fn_024452a4() {
    sentinel_record::initialize<&data_104c787c, &data_104c7880, &data_104c7884, &data_104c7888,
                                &data_100b6b14, &data_100b6b18>();
}
