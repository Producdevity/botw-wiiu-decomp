#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c0ec, data_1048c0f0, data_100fc598,
                            Pointer, data_1048c0e4, data_1048c0e8, data_100fc588,
                            Pointer, data_10485ed8, data_10486e88, data_100fc578,
                            Pointer, data_10485ed0, data_10486d38, data_100fc568);

extern "C" bool fn_026369d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
