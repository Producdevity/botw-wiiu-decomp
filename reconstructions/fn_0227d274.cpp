#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489400, data_10489404, data_1006b50c,
                            Pointer, data_10487160, data_1048715c, data_1006b4fc,
                            Pointer, data_10487130, data_10487158, data_1006b4ec,
                            Token, data_10485ed4, data_10486d3c, data_1006b4dc,
                            Token, data_10485ed0, data_10486d38, data_1006b4cc);

extern "C" bool fn_0227d274(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
