#include "botw/sentinel_record.h"

extern "C" unsigned data_104be300;

extern "C" float data_104be304;

extern "C" float data_104be308;

extern "C" unsigned data_104be30c;

extern "C" const float data_10097200;

extern "C" const float data_10097204;

extern "C" void fn_02391b70() {
    sentinel_record::initialize<&data_104be300, &data_104be304, &data_104be308, &data_104be30c,
                                &data_10097200, &data_10097204>();
}
