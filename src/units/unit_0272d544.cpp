#include "botw/sentinel_record.h"

extern "C" unsigned data_104e1970;

extern "C" float data_104e1974;

extern "C" float data_104e1978;

extern "C" unsigned data_104e197c;

extern "C" const float data_1011f384;

extern "C" const float data_1011f388;

extern "C" void fn_0272d544() {
    sentinel_record::initialize<&data_104e1970, &data_104e1974, &data_104e1978, &data_104e197c,
                                &data_1011f384, &data_1011f388>();
}
