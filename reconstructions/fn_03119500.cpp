#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487e80, data_10487e7c, data_1028254c,
                            Pointer, data_10487e78, data_10487e74, data_1028253c,
                            Pointer, data_10485ed4, data_10486d3c, data_1028252c,
                            Pointer, data_10485ed0, data_10486d38, data_1028251c);

extern "C" bool fn_03119500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
