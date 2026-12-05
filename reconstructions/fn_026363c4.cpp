#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c0d8, data_1048c0d4, data_100fc1bc,
                            Pointer, data_1048c0d0, data_1048c0cc, data_100fc19c,
                            Pointer, data_10485ed8, data_10486e88, data_100fc18c,
                            Pointer, data_10485ed0, data_10486d38, data_100fc17c);

extern "C" bool fn_026363c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
