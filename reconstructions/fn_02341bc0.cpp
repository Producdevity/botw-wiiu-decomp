#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489f54, data_10489f58, data_10089c78,
                            Pointer, data_10489f3c, data_10489f40, data_10089c68,
                            Pointer, data_10487130, data_10487158, data_10089c58,
                            Token, data_10485ed4, data_10486d3c, data_10089c48,
                            Token, data_10485ed0, data_10486d38, data_10089c38);

extern "C" bool fn_02341bc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
