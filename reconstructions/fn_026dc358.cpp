#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b21c, data_1048b220, data_10115428,
                            Pointer, data_1048b214, data_1048b218, data_10115418,
                            Pointer, data_10485ed8, data_10486e88, data_10115408,
                            Pointer, data_10485ed0, data_10486d38, data_101153f8);

extern "C" bool fn_026dc358(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
