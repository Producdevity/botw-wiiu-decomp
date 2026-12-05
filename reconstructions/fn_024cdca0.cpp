#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b270, data_1048b26c, data_100c9154,
                            Pointer, data_1048b268, data_1048b264, data_100c9144,
                            Pointer, data_1048b260, data_1048b25c, data_100c90ec,
                            Token, data_10485ed8, data_10486e88, data_100c90dc,
                            Token, data_10485ed0, data_10486d38, data_100c90cc);

extern "C" bool fn_024cdca0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
