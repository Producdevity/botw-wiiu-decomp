#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bdcc, data_1048bdd0, data_100ef3c0,
                            Pointer, data_1048b668, data_1048b664, data_100ef3b0,
                            Pointer, data_10485ed8, data_10486e88, data_100ef378,
                            Pointer, data_10485ed0, data_10486d38, data_100ef368);

extern "C" bool fn_025d4520(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
