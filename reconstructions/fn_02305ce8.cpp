#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bd0, data_10489bd4, data_1007f89c,
                            Pointer, data_10489128, data_1048912c, data_1007f88c,
                            Pointer, data_10487130, data_10487158, data_1007f87c,
                            Token, data_10485ed4, data_10486d3c, data_1007f86c,
                            Token, data_10485ed0, data_10486d38, data_1007f85c);

extern "C" bool fn_02305ce8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
