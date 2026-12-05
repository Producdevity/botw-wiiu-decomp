#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b480, data_1048b484, data_100d11ac,
                            Pointer, data_104892c8, data_1048b1fc, data_100d115c,
                            Pointer, data_10485ed8, data_10486e88, data_100d114c,
                            Pointer, data_10485ed0, data_10486d38, data_100d113c);

extern "C" bool fn_02501500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
