#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c370, data_1048c374, data_10106c64,
                            Pointer, data_1048c368, data_1048c36c, data_10106c54,
                            Pointer, data_10486e8c, data_10486e90, data_10106c44,
                            Token, data_10485ed8, data_10486e88, data_10106c34,
                            Token, data_10485ed0, data_10486d38, data_10106c24);

extern "C" bool fn_02679310(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
