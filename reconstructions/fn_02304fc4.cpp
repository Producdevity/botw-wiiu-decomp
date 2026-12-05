#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bb0, data_10489bb4, data_1007f254,
                            Pointer, data_10489128, data_1048912c, data_1007f244,
                            Pointer, data_10487130, data_10487158, data_1007f234,
                            Token, data_10485ed4, data_10486d3c, data_1007f224,
                            Token, data_10485ed0, data_10486d38, data_1007f214);

extern "C" bool fn_02304fc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
