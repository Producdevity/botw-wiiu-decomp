#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048957c, data_10489578, data_1006f060,
                            Pointer, data_104894e0, data_104894e4, data_1006f050,
                            Pointer, data_10485ed4, data_10486d3c, data_1006f040,
                            Pointer, data_10485ed0, data_10486d38, data_1006f030);

extern "C" bool fn_0229c050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
