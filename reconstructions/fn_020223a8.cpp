#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104867bc, data_104867b8, data_10003f64,
                            Pointer, data_10486330, data_10486334, data_10003f34,
                            Pointer, data_10485ce0, data_10485ce4, data_10003ed4,
                            Token, data_10485cd8, data_10485cdc, data_10003eb4,
                            Token, data_10485cd0, data_10485cd4, data_10003dc4);

extern "C" bool fn_020223a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
