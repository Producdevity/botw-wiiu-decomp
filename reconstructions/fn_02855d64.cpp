#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d6d8, data_1048d6dc, data_10146d10,
                            Pointer, data_1048d6d0, data_1048d6d4, data_10146d00,
                            Pointer, data_10485ed8, data_10486e88, data_10146cf0,
                            Pointer, data_10485ed0, data_10486d38, data_10146ce0);

extern "C" bool fn_02855d64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
