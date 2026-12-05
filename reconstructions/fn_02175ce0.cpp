#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488088, data_1048808c, data_10035ff0,
                            Pointer, data_10487eb8, data_10487ebc, data_10035fe0,
                            Pointer, data_10485ed4, data_10486d3c, data_10035fd0,
                            Pointer, data_10485ed0, data_10486d38, data_10035fc0);

extern "C" bool fn_02175ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
