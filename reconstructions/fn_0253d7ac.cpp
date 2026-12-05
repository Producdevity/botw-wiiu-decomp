#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b7b0, data_1048b7b4, data_100d9918,
                            Pointer, data_1048b7a8, data_1048b7ac, data_100d9908,
                            Pointer, data_10485ed8, data_10486e88, data_100d98f8,
                            Pointer, data_10485ed0, data_10486d38, data_100d98e8);

extern "C" bool fn_0253d7ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
