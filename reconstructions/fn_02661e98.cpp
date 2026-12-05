#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c2a8, data_1048c2ac, data_10103328,
                            Pointer, data_1048c298, data_1048c29c, data_101032f0,
                            Pointer, data_104892c8, data_1048b1fc, data_101032b8,
                            Token, data_10485ed8, data_10486e88, data_101032a8,
                            Token, data_10485ed0, data_10486d38, data_10103298);

extern "C" bool fn_02661e98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
