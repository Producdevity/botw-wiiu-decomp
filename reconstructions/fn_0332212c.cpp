#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104870d8, data_1048b0dc, data_102af47c,
                            Token, data_10485cd8, data_10485cdc, data_102af46c,
                            Token, data_10485cd0, data_10485cd4, data_102af45c);

extern "C" bool fn_0332212c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
