#include "botw/sentinel_record.h"

extern "C" unsigned data_104aba68;

extern "C" float data_104aba6c;

extern "C" float data_104aba70;

extern "C" unsigned data_104aba74;

extern "C" const float data_1004fff4;

extern "C" const float data_1004fff8;

extern "C" void fn_021fa550() {
    sentinel_record::initialize<&data_104aba68, &data_104aba6c, &data_104aba70, &data_104aba74,
                                &data_1004fff4, &data_1004fff8>();
}
