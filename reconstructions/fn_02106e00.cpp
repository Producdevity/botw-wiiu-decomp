#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048788c, data_10487890, data_10021f48,
                            Pointer, data_10487874, data_10487878, data_10021ef8,
                            Pointer, data_10485ed4, data_10486d3c, data_10021ee8,
                            Pointer, data_10485ed0, data_10486d38, data_10021ed8);

extern "C" bool fn_02106e00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
