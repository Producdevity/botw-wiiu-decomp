#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104890d0, data_104890d4, data_10063944,
                            Pointer, data_104879f8, data_104879fc, data_10063934,
                            Pointer, data_10485ed4, data_10486d3c, data_10063914,
                            Pointer, data_10485ed0, data_10486d38, data_10063904);

extern "C" bool fn_02258ff4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
