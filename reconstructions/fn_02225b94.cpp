#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488198, data_1048819c, data_1005ab50,
                            Pointer, data_10487c80, data_10487c84, data_1005ab40,
                            Pointer, data_10485ed4, data_10486d3c, data_1005ab30,
                            Pointer, data_10485ed0, data_10486d38, data_1005ab20);

extern "C" bool fn_02225b94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
