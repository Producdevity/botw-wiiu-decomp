#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048afb8, data_1048afbc, data_100bc1ec,
                            Pointer, data_1048af2c, data_1048af30, data_100bc1dc,
                            Pointer, data_10485ed4, data_10486d3c, data_100bc1cc,
                            Pointer, data_10485ed0, data_10486d38, data_100bc1bc);

extern "C" bool fn_02462704(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
