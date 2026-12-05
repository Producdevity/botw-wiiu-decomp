#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489130, data_10489134, data_10064ad8,
                            Pointer, data_10489128, data_1048912c, data_10064ac8,
                            Pointer, data_10487130, data_10487158, data_10064ab8,
                            Token, data_10485ed4, data_10486d3c, data_10064aa8,
                            Token, data_10485ed0, data_10486d38, data_10064a98);

extern "C" bool fn_0225e310(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
