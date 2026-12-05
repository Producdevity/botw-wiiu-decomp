#include "botw/sentinel_record.h"

extern "C" unsigned data_104bbc2c;

extern "C" float data_104bbc30;

extern "C" float data_104bbc34;

extern "C" unsigned data_104bbc38;

extern "C" const float data_1008fb94;

extern "C" const float data_1008fb98;

extern "C" void fn_02362c3c() {
    sentinel_record::initialize<&data_104bbc2c, &data_104bbc30, &data_104bbc34, &data_104bbc38,
                                &data_1008fb94, &data_1008fb98>();
}
