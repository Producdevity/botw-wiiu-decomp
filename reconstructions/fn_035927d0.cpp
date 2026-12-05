#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486c60, data_10495410, data_102e6a7c,
                            Pointer, data_10485f08, data_1048b0d8, data_102e6a6c,
                            Pointer, data_10485eec, data_104868ec, data_102e6a5c,
                            Pointer, data_10485ee8, data_10486a8c, data_102e6a4c);

extern "C" bool fn_035927d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
