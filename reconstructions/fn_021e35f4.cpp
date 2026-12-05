#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104887d4, data_104887d8, data_1004ae58,
                            Pointer, data_10487c80, data_10487c84, data_1004ae48,
                            Pointer, data_10485ed4, data_10486d3c, data_1004ae38,
                            Pointer, data_10485ed0, data_10486d38, data_1004ae28);

extern "C" bool fn_021e35f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
