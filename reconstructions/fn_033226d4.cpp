#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104870dc, data_1048b0e0, data_102af9b4,
                            Pointer, data_104870d8, data_1048b0dc, data_102af9a4,
                            Pointer, data_10485cd8, data_10485cdc, data_102af994,
                            Pointer, data_10485cd0, data_10485cd4, data_102af984);

extern "C" bool fn_033226d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
