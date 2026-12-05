#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b2b0, data_1048b2ac, data_100c9acc,
                            Pointer, data_1048b2a8, data_1048b2a4, data_100c9abc,
                            Pointer, data_1048b2a0, data_1048b29c, data_100c9aac,
                            Token, data_10485ed8, data_10486e88, data_100c9a9c,
                            Token, data_10485ed0, data_10486d38, data_100c9a8c);

extern "C" bool fn_024d179c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
