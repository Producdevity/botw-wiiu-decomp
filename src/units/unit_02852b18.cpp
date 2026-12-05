#include "botw/sentinel_record.h"

extern "C" unsigned data_104e96e4;

extern "C" float data_104e96e8;

extern "C" float data_104e96ec;

extern "C" unsigned data_104e96f0;

extern "C" const float data_1014689c;

extern "C" const float data_101468a0;

extern "C" void fn_02852b18() {
    sentinel_record::initialize<&data_104e96e4, &data_104e96e8, &data_104e96ec, &data_104e96f0,
                                &data_1014689c, &data_101468a0>();
}
