#include "botw/sentinel_record.h"

extern "C" unsigned data_104f1790;

extern "C" float data_104f1794;

extern "C" float data_104f1798;

extern "C" unsigned data_104f179c;

extern "C" const float data_10166668;

extern "C" const float data_1016666c;

extern "C" void fn_02921fa0() {
    sentinel_record::initialize<&data_104f1790, &data_104f1794, &data_104f1798, &data_104f179c,
                                &data_10166668, &data_1016666c>();
}
