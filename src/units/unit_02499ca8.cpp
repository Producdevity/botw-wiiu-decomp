#include "botw/runtime_type_chain.h"

extern "C" void fn_024996c8(void* object);

extern "C" void fn_02499734(void* object);

extern "C" void fn_02af3048(void* resource);

extern "C" void fn_033222a8(void* object, void* other);

namespace {
struct ResourceOwner {
    unsigned char unknown_0[0x558];
    void* resource;
};
} // namespace

extern "C" void fn_024997cc(void* object, void* other) {
    fn_024996c8(object);
    fn_02499734(object);
    void* resource = static_cast<ResourceOwner*>(object)->resource;
    if (resource != 0) {
        fn_02af3048(resource);
        static_cast<ResourceOwner*>(object)->resource = 0;
    }
    fn_033222a8(object, other);
}

extern "C" bool fn_02499cfc(void* p) { return true; }

extern "C" bool fn_02499d38(void* p) { return false; }

extern "C" const float data_100c392c;

extern "C" float fn_02499d7c(void* p) { return data_100c392c; }

extern "C" bool fn_02499d88(void* p) { return false; }

extern "C" bool fn_02499d90(void* p) { return false; }

extern "C" bool fn_02499da0(void* p) { return false; }

extern "C" bool fn_02499da8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b0e4, data_1048b0e8, data_100c391c, Pointer,
                            data_104870dc, data_1048b0e0, data_100c390c, Pointer, data_104870d8,
                            data_1048b0dc, data_100c38fc, Token, data_10485cd8, data_10485cdc,
                            data_100c38ec, Token, data_10485cd0, data_10485cd4, data_100c38dc);

extern "C" bool fn_02499f08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
