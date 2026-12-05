#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489be8, data_10489bec, data_1007fd8c,
                            Pointer, data_10489128, data_1048912c, data_1007fd7c,
                            Pointer, data_10487130, data_10487158, data_1007fd6c,
                            Token, data_10485ed4, data_10486d3c, data_1007fd5c,
                            Token, data_10485ed0, data_10486d38, data_1007fd4c);

extern "C" bool fn_02306548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
