#include "botw/sentinel_record.h"

extern "C" unsigned data_104bc180;

extern "C" float data_104bc184;

extern "C" float data_104bc188;

extern "C" unsigned data_104bc18c;

extern "C" const float data_10090c58;

extern "C" const float data_10090c5c;

extern "C" void fn_02369f30() {
    sentinel_record::initialize<&data_104bc180, &data_104bc184, &data_104bc188, &data_104bc18c,
                                &data_10090c58, &data_10090c5c>();
}
