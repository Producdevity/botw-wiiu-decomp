#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d0b0, data_1048d0b4, data_101385fc,
                            Pointer, data_1048d0a8, data_1048d0ac, data_101385ec,
                            Pointer, data_10485ed8, data_10486e88, data_101385dc,
                            Pointer, data_10485ed0, data_10486d38, data_101385cc);

extern "C" bool fn_027eea98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
