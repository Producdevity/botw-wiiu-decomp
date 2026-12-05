#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bc8, data_10489bcc, data_1007f708,
                            Pointer, data_10489128, data_1048912c, data_1007f6f8,
                            Pointer, data_10487130, data_10487158, data_1007f6e8,
                            Token, data_10485ed4, data_10486d3c, data_1007f6d8,
                            Token, data_10485ed0, data_10486d38, data_1007f6c8);

extern "C" bool fn_023059c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
