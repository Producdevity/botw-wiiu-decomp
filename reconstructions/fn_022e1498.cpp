#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104896a0, data_104896a4, data_1007911c,
                            Pointer, data_10489698, data_1048969c, data_1007910c,
                            Pointer, data_10485ed4, data_10486d3c, data_100790fc,
                            Pointer, data_10485ed0, data_10486d38, data_100790ec);

extern "C" bool fn_022e1498(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
