#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b610, data_1048b614, data_100d41e8,
                            Pointer, data_1048b608, data_1048b60c, data_100d41d8,
                            Pointer, data_104892c8, data_1048b1fc, data_100d41b8,
                            Token, data_10485ed8, data_10486e88, data_100d41a8,
                            Token, data_10485ed0, data_10486d38, data_100d4198);

extern "C" bool fn_02510758(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
