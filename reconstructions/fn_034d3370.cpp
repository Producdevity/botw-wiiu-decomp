#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492644, data_10492640, data_102cd438,
                            Pointer, data_10485f08, data_1048b0d8, data_102cd428,
                            Pointer, data_10485eec, data_104868ec, data_102cd3b0,
                            Pointer, data_10485ee8, data_10486a8c, data_102cd380);

extern "C" bool fn_034d3370(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
