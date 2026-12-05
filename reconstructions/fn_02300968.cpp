#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489b48, data_10489b4c, data_1007e1b0,
                            Pointer, data_10487160, data_1048715c, data_1007e1a0,
                            Pointer, data_10487130, data_10487158, data_1007e190,
                            Token, data_10485ed4, data_10486d3c, data_1007e180,
                            Token, data_10485ed0, data_10486d38, data_1007e170);

extern "C" bool fn_02300968(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
