#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c434, data_1048c438, data_1010a890,
                            Pointer, data_1048b3d8, data_1048b3dc, data_1010a880,
                            Pointer, data_10485ed8, data_10486e88, data_1010a870,
                            Pointer, data_10485ed0, data_10486d38, data_1010a860);

extern "C" bool fn_0268f7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
