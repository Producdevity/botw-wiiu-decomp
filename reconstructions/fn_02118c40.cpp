#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487a20, data_10487a24, data_10025e78,
                            Pointer, data_104879f8, data_104879fc, data_10025e68,
                            Pointer, data_10485ed4, data_10486d3c, data_10025e48,
                            Pointer, data_10485ed0, data_10486d38, data_10025e38);

extern "C" bool fn_02118c40(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
