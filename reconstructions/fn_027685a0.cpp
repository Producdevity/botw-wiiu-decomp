#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc80, data_1048cc84, data_10128658,
                            Pointer, data_1048bd38, data_1048bd34, data_10128648,
                            Pointer, data_10485ed8, data_10486e88, data_10128610,
                            Pointer, data_10485ed0, data_10486d38, data_10128600);

extern "C" bool fn_027685a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
