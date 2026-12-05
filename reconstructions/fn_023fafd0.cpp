#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a978, data_1048a97c, data_100a9870,
                            Pointer, data_10487f38, data_10487f3c, data_100a9860,
                            Pointer, data_10485ed4, data_10486d3c, data_100a9828,
                            Pointer, data_10485ed0, data_10486d38, data_100a9818);

extern "C" bool fn_023fafd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
