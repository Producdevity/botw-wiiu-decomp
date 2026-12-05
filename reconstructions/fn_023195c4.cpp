#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489d58, data_10489d5c, data_10084224,
                            Pointer, data_10489d50, data_10489d54, data_10084214,
                            Pointer, data_10485ed4, data_10486d3c, data_10084204,
                            Pointer, data_10485ed0, data_10486d38, data_100841f4);

extern "C" bool fn_023195c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
