#include "botw/sentinel_record.h"

extern "C" unsigned data_104dc034;

extern "C" float data_104dc038;

extern "C" float data_104dc03c;

extern "C" unsigned data_104dc040;

extern "C" const float data_101079dc;

extern "C" const float data_101079e0;

extern "C" void fn_0267bf94() {
    sentinel_record::initialize<&data_104dc034, &data_104dc038, &data_104dc03c, &data_104dc040,
                                &data_101079dc, &data_101079e0>();
}
