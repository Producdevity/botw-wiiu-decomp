#include "botw/sentinel_record.h"

extern "C" unsigned data_104e5aa4;

extern "C" float data_104e5aa8;

extern "C" float data_104e5aac;

extern "C" unsigned data_104e5ab0;

extern "C" const float data_101361dc;

extern "C" const float data_101361e0;

extern "C" void fn_027e54fc() {
    sentinel_record::initialize<&data_104e5aa4, &data_104e5aa8, &data_104e5aac, &data_104e5ab0,
                                &data_101361dc, &data_101361e0>();
}
