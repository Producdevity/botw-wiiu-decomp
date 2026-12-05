#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e170, data_1048e174, data_1016ea28,
                            Pointer, data_1048c4fc, data_1048c500, data_1016ea18,
                            Pointer, data_10485ed8, data_10486e88, data_1016ea08,
                            Pointer, data_10485ed0, data_10486d38, data_1016e9f8);

extern "C" bool fn_02962f68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
