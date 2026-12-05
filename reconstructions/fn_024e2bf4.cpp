#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b380, data_1048b384, data_100cbef8,
                            Pointer, data_1048b36c, data_1048b368, data_100cbee8,
                            Pointer, data_10485ed8, data_10486e88, data_100cbed8,
                            Pointer, data_10485ed0, data_10486d38, data_100cbec8);

extern "C" bool fn_024e2bf4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
