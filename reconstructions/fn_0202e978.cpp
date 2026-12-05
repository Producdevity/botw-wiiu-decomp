#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104868f4, data_104868f8, data_100053bc,
                            Pointer, data_10486a90, data_10486a94, data_1000538c,
                            Pointer, data_10485cd8, data_10485cdc, data_1000537c,
                            Pointer, data_10485cd0, data_10485cd4, data_1000528c);

extern "C" bool fn_0202e978(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
