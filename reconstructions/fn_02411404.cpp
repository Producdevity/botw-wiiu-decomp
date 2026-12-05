#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489f20, data_10489f1c, data_100ad400,
                            Pointer, data_104875b8, data_104875bc, data_100ad3f0,
                            Pointer, data_10485ed4, data_10486d3c, data_100ad3e0,
                            Pointer, data_10485ed0, data_10486d38, data_100ad3d0);

extern "C" bool fn_02411404(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
