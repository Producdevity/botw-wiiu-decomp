#include "botw/sentinel_record.h"

extern "C" unsigned data_104dbeb4;

extern "C" float data_104dbeb8;

extern "C" float data_104dbebc;

extern "C" unsigned data_104dbec0;

extern "C" const float data_10107824;

extern "C" const float data_10107828;

extern "C" void fn_0267bcc8() {
    sentinel_record::initialize<&data_104dbeb4, &data_104dbeb8, &data_104dbebc, &data_104dbec0,
                                &data_10107824, &data_10107828>();
}
