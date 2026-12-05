#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104867d4, data_1048b0d4, data_1031e800,
                            Pointer, data_10485f08, data_1048b0d8, data_1031e790,
                            Pointer, data_10485eec, data_104868ec, data_1031e780,
                            Pointer, data_10485ee8, data_10486a8c, data_1031e770);

extern "C" bool fn_037e55e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
