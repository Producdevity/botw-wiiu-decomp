#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489c88, data_10489c8c, data_10081bec,
                            Pointer, data_10489c70, data_10489c74, data_10081bdc,
                            Pointer, data_10485ed4, data_10486d3c, data_10081bcc,
                            Pointer, data_10485ed0, data_10486d38, data_10081bbc);

extern "C" bool fn_0230dd00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
