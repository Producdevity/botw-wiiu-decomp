#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e3d8, data_1048e3dc, data_10178358,
                            Pointer, data_1048c1b0, data_1048c1b4, data_10178348,
                            Pointer, data_10485ed8, data_10486e88, data_10178338,
                            Pointer, data_10485ed0, data_10486d38, data_10178328);

extern "C" bool fn_029ac674(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
