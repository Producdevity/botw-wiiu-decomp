#include "botw/sentinel_record.h"

extern "C" unsigned data_104dea80;

extern "C" float data_104dea84;

extern "C" float data_104dea88;

extern "C" unsigned data_104dea8c;

extern "C" const float data_10114a1c;

extern "C" const float data_10114a20;

extern "C" void fn_026d7e68() {
    sentinel_record::initialize<&data_104dea80, &data_104dea84, &data_104dea88, &data_104dea8c,
                                &data_10114a1c, &data_10114a20>();
}
