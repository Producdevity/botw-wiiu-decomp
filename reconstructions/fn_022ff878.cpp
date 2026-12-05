#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104870ac, data_10489b2c, data_1007dcb8,
                            Pointer, data_104870a8, data_104870a4, data_1007dca8,
                            Pointer, data_10485ed4, data_10486d3c, data_1007dc98,
                            Pointer, data_10485ed0, data_10486d38, data_1007dc88);

extern "C" bool fn_022ff878(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
