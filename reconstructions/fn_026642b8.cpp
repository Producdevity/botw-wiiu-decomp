#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c298, data_1048c29c, data_10103668,
                            Pointer, data_104892c8, data_1048b1fc, data_10103648,
                            Pointer, data_10485ed8, data_10486e88, data_10103638,
                            Pointer, data_10485ed0, data_10486d38, data_10103628);

extern "C" bool fn_026642b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
