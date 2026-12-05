#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c208, data_1048c20c, data_101011fc,
                            Pointer, data_1048c204, data_1048c200, data_101011ec,
                            Pointer, data_10485ed8, data_10486e88, data_101011dc,
                            Pointer, data_10485ed0, data_10486d38, data_101011cc);

extern "C" bool fn_02656cac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
