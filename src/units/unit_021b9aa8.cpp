#include "botw/sentinel_record.h"

extern "C" unsigned data_104a9614;

extern "C" float data_104a9618;

extern "C" float data_104a961c;

extern "C" unsigned data_104a9620;

extern "C" const float data_10041b84;

extern "C" const float data_10041b88;

extern "C" void fn_021b9aa8() {
    sentinel_record::initialize<&data_104a9614, &data_104a9618, &data_104a961c, &data_104a9620,
                                &data_10041b84, &data_10041b88>();
}
