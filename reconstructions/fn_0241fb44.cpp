#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048abb0, data_1048abac, data_100b012c,
                            Pointer, data_104892e0, data_104892e4, data_100b011c,
                            Pointer, data_10485ed4, data_10486d3c, data_100b010c,
                            Pointer, data_10485ed0, data_10486d38, data_100b00fc);

extern "C" bool fn_0241fb44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
