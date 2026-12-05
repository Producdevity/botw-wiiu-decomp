#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db04, data_1048db00, data_10155c9c,
                            Pointer, data_10488fc8, data_1048c144, data_10155c5c,
                            Pointer, data_10485ed8, data_10486e88, data_10155c4c,
                            Pointer, data_10485ed0, data_10486d38, data_10155c3c);

extern "C" bool fn_028b6350(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
