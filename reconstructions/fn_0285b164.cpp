#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d708, data_1048d70c, data_101479ac,
                            Pointer, data_1048c888, data_1048c884, data_1014799c,
                            Pointer, data_10485ed8, data_10486e88, data_1014798c,
                            Pointer, data_10485ed0, data_10486d38, data_1014797c);

extern "C" bool fn_0285b164(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
