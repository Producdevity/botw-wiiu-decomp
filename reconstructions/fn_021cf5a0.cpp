#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488620, data_1048861c, data_10045c48,
                            Pointer, data_10487130, data_10487158, data_10045c38,
                            Pointer, data_10485ed4, data_10486d3c, data_10045c28,
                            Pointer, data_10485ed0, data_10486d38, data_10045c18);

extern "C" bool fn_021cf5a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
