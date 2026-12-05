#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c02c, data_1048c030, data_100f959c,
                            Pointer, data_1048b1d4, data_1048b1d8, data_100f958c,
                            Pointer, data_10485ed8, data_10486e88, data_100f957c,
                            Pointer, data_10485ed0, data_10486d38, data_100f956c);

extern "C" bool fn_026235bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
