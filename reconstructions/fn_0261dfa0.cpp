#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bff4, data_1048bff8, data_100f8880,
                            Pointer, data_1048ba2c, data_1048ba28, data_100f8870,
                            Pointer, data_10485ed8, data_10486e88, data_100f8860,
                            Pointer, data_10485ed0, data_10486d38, data_100f8850);

extern "C" bool fn_0261dfa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
