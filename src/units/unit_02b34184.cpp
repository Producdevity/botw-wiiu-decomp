#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad78;

extern "C" float data_1050ad7c;

extern "C" float data_1050ad80;

extern "C" unsigned data_1050ad84;

extern "C" const float data_101acfa0;

extern "C" const float data_101acfa4;

extern "C" void fn_02b34184() {
    sentinel_record::initialize<&data_1050ad78, &data_1050ad7c, &data_1050ad80, &data_1050ad84,
                                &data_101acfa0, &data_101acfa4>();
}
