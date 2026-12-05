#include "botw/sentinel_record.h"

extern "C" unsigned data_104cbd74;

extern "C" float data_104cbd78;

extern "C" float data_104cbd7c;

extern "C" unsigned data_104cbd80;

extern "C" const float data_100ca174;

extern "C" const float data_100ca178;

extern "C" void fn_024d4cbc() {
    sentinel_record::initialize<&data_104cbd74, &data_104cbd78, &data_104cbd7c, &data_104cbd80,
                                &data_100ca174, &data_100ca178>();
}
