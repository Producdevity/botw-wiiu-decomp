#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489dc8, data_10489dcc, data_10085288,
                            Pointer, data_10489dc0, data_10489dc4, data_10085278,
                            Pointer, data_10485ed4, data_10486d3c, data_10085268,
                            Pointer, data_10485ed0, data_10486d38, data_10085258);

extern "C" bool fn_0231e178(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
