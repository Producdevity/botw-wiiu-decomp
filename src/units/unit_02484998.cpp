#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02a3e4e4(void* object, unsigned flags);

extern "C" void fn_02483eb4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02a3e4e4, 0, 0>(object, release_flags);
}

extern "C" bool fn_02484c24(void* p) { return false; }

extern "C" const float data_100c1ae0;

extern "C" float fn_02484c2c(void* p) { return data_100c1ae0; }

extern "C" bool fn_02484c38(void* p) { return false; }

extern "C" bool fn_02484c40(void* p) { return false; }

extern "C" bool fn_02484c4c(void* p) { return true; }

extern "C" unsigned fn_02484c58(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_02484c60(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" unsigned fn_02484c68(void* p) { return *(unsigned*)((char*)p + 52); }

extern "C" unsigned fn_02484c70(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" bool fn_02484c78(void* p) { return false; }

extern "C" bool fn_02484c80(void* p) { return false; }

extern "C" bool fn_02484c88(void* p) { return false; }

extern "C" bool fn_02484c90(void* p) { return false; }

extern "C" bool fn_02484c98(void* p) { return false; }

extern "C" bool fn_02484ca0(void* p) { return false; }

extern "C" bool fn_02484ca8(void* p) { return false; }

extern "C" bool fn_02484cb0(void* p) { return false; }

extern "C" bool fn_02484cc0(void* p) { return false; }

extern "C" bool fn_02484cc8(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b0bc, data_1048b0c0, data_100c1ab0, Pointer,
                            data_1048643c, data_104864b0, data_100c1aa0, Pointer, data_1048624c,
                            data_104864ac, data_100c1a80, Pointer, data_1048623c, data_104864a8,
                            data_100c1a60);

extern "C" bool fn_02484cd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char fn_02484dcc(void* p) { return *((unsigned char*)p + 92); }

extern "C" unsigned fn_02484dd4(void* p) { return *(unsigned*)((char*)p + 88); }
