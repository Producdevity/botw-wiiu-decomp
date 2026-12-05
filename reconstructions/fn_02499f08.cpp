#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b0e4, data_1048b0e8, data_100c391c,
                            Pointer, data_104870dc, data_1048b0e0, data_100c390c,
                            Pointer, data_104870d8, data_1048b0dc, data_100c38fc,
                            Token, data_10485cd8, data_10485cdc, data_100c38ec,
                            Token, data_10485cd0, data_10485cd4, data_100c38dc);

extern "C" bool fn_02499f08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
