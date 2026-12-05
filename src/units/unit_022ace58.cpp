#include "botw/sentinel_record.h"

extern "C" unsigned data_104b36ac;

extern "C" float data_104b36b0;

extern "C" float data_104b36b4;

extern "C" unsigned data_104b36b8;

extern "C" const float data_100728cc;

extern "C" const float data_100728d0;

extern "C" void fn_022ace58() {
    sentinel_record::initialize<&data_104b36ac, &data_104b36b0, &data_104b36b4, &data_104b36b8,
                                &data_100728cc, &data_100728d0>();
}
