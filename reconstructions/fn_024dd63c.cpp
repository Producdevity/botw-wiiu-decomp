#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b2f4, data_1048b2f8, data_100cb110,
                            Pointer, data_1048b2f0, data_1048b2ec, data_100cb100,
                            Pointer, data_1048b2a0, data_1048b29c, data_100cb0f0,
                            Token, data_10485ed8, data_10486e88, data_100cb0e0,
                            Token, data_10485ed0, data_10486d38, data_100cb0d0);

extern "C" bool fn_024dd63c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
