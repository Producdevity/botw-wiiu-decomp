#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a98, data_10487a9c, data_10027574,
                            Pointer, data_104879f8, data_104879fc, data_10027564,
                            Pointer, data_10485ed4, data_10486d3c, data_10027544,
                            Pointer, data_10485ed0, data_10486d38, data_10027534);

extern "C" bool fn_02122bec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
