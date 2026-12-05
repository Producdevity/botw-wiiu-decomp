#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a72c, data_1048a730, data_100a23e8,
                            Pointer, data_104898fc, data_10489900, data_100a23d8,
                            Pointer, data_10485ed4, data_10486d3c, data_100a23c8,
                            Pointer, data_10485ed0, data_10486d38, data_100a23b8);

extern "C" bool fn_023caccc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
