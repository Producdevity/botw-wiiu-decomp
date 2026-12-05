#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489210, data_1048920c, data_100b4bac,
                            Pointer, data_10487130, data_10487158, data_100b4b9c,
                            Pointer, data_10485ed4, data_10486d3c, data_100b4b8c,
                            Pointer, data_10485ed0, data_10486d38, data_100b4b7c);

extern "C" bool fn_02438d00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
