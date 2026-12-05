#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104898a4, data_104898a8, data_1007676c,
                            Pointer, data_10487104, data_10487108, data_1007675c,
                            Pointer, data_10485ed4, data_10486d3c, data_1007673c,
                            Pointer, data_10485ed0, data_10486d38, data_1007672c);

extern "C" bool fn_022cbf38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
