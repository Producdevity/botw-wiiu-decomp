#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c7c4, data_1048c7c8, data_101173b0,
                            Pointer, data_1048b2a8, data_1048b2a4, data_101173a0,
                            Pointer, data_1048b2a0, data_1048b29c, data_10117390,
                            Token, data_10485ed8, data_10486e88, data_10117380,
                            Token, data_10485ed0, data_10486d38, data_10117370);

extern "C" bool fn_026e6d24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
