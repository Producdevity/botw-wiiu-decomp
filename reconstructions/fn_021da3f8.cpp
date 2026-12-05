#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104886e4, data_104886e8, data_100489e8,
                            Pointer, data_104879ac, data_104879a8, data_100489d8,
                            Pointer, data_10485ed4, data_10486d3c, data_100489c8,
                            Pointer, data_10485ed0, data_10486d38, data_100489b8);

extern "C" bool fn_021da3f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
