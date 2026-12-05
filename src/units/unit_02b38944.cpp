#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b038;

extern "C" float data_1050b03c;

extern "C" float data_1050b040;

extern "C" unsigned data_1050b044;

extern "C" const float data_101ad850;

extern "C" const float data_101ad854;

extern "C" void fn_02b38944() {
    sentinel_record::initialize<&data_1050b038, &data_1050b03c, &data_1050b040, &data_1050b044,
                                &data_101ad850, &data_101ad854>();
}
