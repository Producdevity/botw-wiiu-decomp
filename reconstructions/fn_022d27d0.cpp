#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104898e0, data_104898dc, data_100777a0,
                            Pointer, data_104898d4, data_104898d8, data_10077790,
                            Pointer, data_10485ed4, data_10486d3c, data_10077780,
                            Pointer, data_10485ed0, data_10486d38, data_10077770);

extern "C" bool fn_022d27d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
