#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cef4, data_1048cef0, data_10132c00,
                            Pointer, data_1048ceb4, data_1048ceb0, data_10132bc0,
                            Pointer, data_10485ed8, data_10486e88, data_10132bb0,
                            Pointer, data_10485ed0, data_10486d38, data_10132ba0);

extern "C" bool fn_027d04bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
