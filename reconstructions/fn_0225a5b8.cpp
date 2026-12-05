#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104890f0, data_104890f4, data_10064014,
                            Pointer, data_10487b74, data_10487b70, data_10064004,
                            Pointer, data_10487130, data_10487158, data_10063ff4,
                            Token, data_10485ed4, data_10486d3c, data_10063fd4,
                            Token, data_10485ed0, data_10486d38, data_10063fc4);

extern "C" bool fn_0225a5b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
