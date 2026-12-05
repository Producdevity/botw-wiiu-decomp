#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489590, data_10489594, data_1006f778,
                            Pointer, data_104894e0, data_104894e4, data_1006f768,
                            Pointer, data_10485ed4, data_10486d3c, data_1006f758,
                            Pointer, data_10485ed0, data_10486d38, data_1006f748);

extern "C" bool fn_0229d554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
