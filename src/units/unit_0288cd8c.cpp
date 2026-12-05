#include "botw/sentinel_record.h"

extern "C" unsigned data_104ebe78;

extern "C" float data_104ebe7c;

extern "C" float data_104ebe80;

extern "C" unsigned data_104ebe84;

extern "C" const float data_1014ea64;

extern "C" const float data_1014ea68;

extern "C" void fn_0288cd8c() {
    sentinel_record::initialize<&data_104ebe78, &data_104ebe7c, &data_104ebe80, &data_104ebe84,
                                &data_1014ea64, &data_1014ea68>();
}
