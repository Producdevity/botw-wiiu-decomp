#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_1048ad60, data_1048ad5c, data_100b4f84,
                            Token, data_1048a98c, data_1048a988, data_100b4f74,
                            Token, data_104877bc, data_104877c0, data_100b4f64,
                            Token, data_1048739c, data_104873a0, data_100b4f54,
                            Token, data_10487388, data_10487384, data_100b4f44,
                            Token, data_10487130, data_10487158, data_100b4f34,
                            Pointer, data_10485ed4, data_10486d3c, data_100b4f24,
                            Token, data_10485ed0, data_10486d38, data_100b4f14);

extern "C" bool fn_0243a8d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
