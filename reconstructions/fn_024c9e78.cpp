#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b208, data_1048b204, data_100c85fc,
                            Pointer, data_104892c8, data_1048b1fc, data_100c85dc,
                            Pointer, data_10485ed8, data_10486e88, data_100c85cc,
                            Pointer, data_10485ed0, data_10486d38, data_100c85bc);

extern "C" bool fn_024c9e78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
