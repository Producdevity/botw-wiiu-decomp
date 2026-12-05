#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487830, data_1048782c, data_100207e0,
                            Pointer, data_1048780c, data_10487810, data_100207d0,
                            Pointer, data_10487130, data_10487158, data_10020798,
                            Token, data_10485ed4, data_10486d3c, data_10020788,
                            Token, data_10485ed0, data_10486d38, data_10020778);

extern "C" bool fn_020fd7d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
