#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b4f0, data_1048b4f4, data_100d0fb4,
                            Pointer, data_1048b4e8, data_1048b4ec, data_100d0fa4,
                            Pointer, data_1048b4e0, data_1048b4e4, data_100d0f94,
                            Token, data_10485ed8, data_10486e88, data_100d0f84,
                            Token, data_10485ed0, data_10486d38, data_100d0f74);

extern "C" bool fn_025004c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
