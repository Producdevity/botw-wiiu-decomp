#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489f14, data_10489f18, data_10089328,
                            Token, data_10489610, data_10489614, data_10089308,
                            Token, data_104877bc, data_104877c0, data_100892f8,
                            Token, data_1048739c, data_104873a0, data_100892e8,
                            Token, data_10487388, data_10487384, data_100892d8,
                            Token, data_10487130, data_10487158, data_100892c8,
                            Pointer, data_10485ed4, data_10486d3c, data_100892b8,
                            Token, data_10485ed0, data_10486d38, data_100892a8);

extern "C" bool fn_0233feec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
