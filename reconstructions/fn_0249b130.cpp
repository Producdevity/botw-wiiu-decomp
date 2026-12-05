#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b11c, data_1048b120, data_100c44a8,
                            Pointer, data_104870dc, data_1048b0e0, data_100c4498,
                            Pointer, data_104870d8, data_1048b0dc, data_100c4488,
                            Token, data_10485cd8, data_10485cdc, data_100c4478,
                            Token, data_10485cd0, data_10485cd4, data_100c4400);

extern "C" bool fn_0249b130(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
