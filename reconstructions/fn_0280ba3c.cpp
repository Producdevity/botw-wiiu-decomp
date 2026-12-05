#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d0e8, data_1048d0ec, data_1013b308,
                            Pointer, data_1048d0e0, data_1048d0e4, data_1013b2b8,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013b2a8,
                            Token, data_10485ed8, data_10486e88, data_1013b298,
                            Token, data_10485ed0, data_10486d38, data_1013b288);

extern "C" bool fn_0280ba3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
