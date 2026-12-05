#include "botw/sentinel_record.h"

extern "C" unsigned data_104a9854;

extern "C" float data_104a9858;

extern "C" float data_104a985c;

extern "C" unsigned data_104a9860;

extern "C" const float data_1004353c;

extern "C" const float data_10043540;

extern "C" void fn_021c2624() {
    sentinel_record::initialize<&data_104a9854, &data_104a9858, &data_104a985c, &data_104a9860,
                                &data_1004353c, &data_10043540>();
}
