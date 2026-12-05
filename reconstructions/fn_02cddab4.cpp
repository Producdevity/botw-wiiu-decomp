#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1049004c, data_104910e8, data_101d98ec,
                            Pointer, data_1048999c, data_104899a0, data_101d98dc,
                            Pointer, data_10487130, data_10487158, data_101d98cc,
                            Token, data_10485ed4, data_10486d3c, data_101d98bc,
                            Token, data_10485ed0, data_10486d38, data_101d98ac);

extern "C" bool fn_02cddab4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
