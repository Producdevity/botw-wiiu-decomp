#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c61c, data_1048c620, data_1011144c,
                            Pointer, data_1048b288, data_1048b284, data_1011142c,
                            Pointer, data_10485ed8, data_10486e88, data_1011141c,
                            Pointer, data_10485ed0, data_10486d38, data_1011140c);

extern "C" bool fn_026c5230(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
