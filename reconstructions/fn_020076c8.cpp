#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104864c8, data_104864cc, data_10001abc,
                            Pointer, data_10485ce0, data_10485ce4, data_10001aac,
                            Pointer, data_10485cd8, data_10485cdc, data_10001a9c,
                            Pointer, data_10485cd0, data_10485cd4, data_10001a8c);

extern "C" bool fn_020076c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
