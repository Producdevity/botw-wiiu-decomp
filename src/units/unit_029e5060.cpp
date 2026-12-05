#include "botw/sentinel_record.h"

extern "C" unsigned data_104fb950;

extern "C" float data_104fb954;

extern "C" float data_104fb958;

extern "C" unsigned data_104fb95c;

extern "C" const float data_101846b8;

extern "C" const float data_101846bc;

extern "C" void fn_029e5060() {
    sentinel_record::initialize<&data_104fb950, &data_104fb954, &data_104fb958, &data_104fb95c,
                                &data_101846b8, &data_101846bc>();
}
