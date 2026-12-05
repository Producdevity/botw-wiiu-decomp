#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489c24, data_10489c20, data_1008056c,
                            Pointer, data_10489128, data_1048912c, data_1008055c,
                            Pointer, data_10487130, data_10487158, data_1008054c,
                            Token, data_10485ed4, data_10486d3c, data_1008053c,
                            Token, data_10485ed0, data_10486d38, data_1008052c);

extern "C" bool fn_02308a6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
