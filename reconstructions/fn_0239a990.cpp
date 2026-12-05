#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a424, data_1048a428, data_10098c30,
                            Pointer, data_1048a41c, data_1048a420, data_10098c20,
                            Pointer, data_10485ed4, data_10486d3c, data_10098c00,
                            Pointer, data_10485ed0, data_10486d38, data_10098bf0);

extern "C" bool fn_0239a990(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
