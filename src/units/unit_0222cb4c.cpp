#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_0222b5d8(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 92) + 0);
}

extern "C" bool fn_0222b5e4(void* p) { return true; }

extern "C" bool fn_0222b5ec(void* p) { return false; }

extern "C" float fn_0222b5f4(void* p) { return *(float*)(*(char**)((char*)p + 80) + 0); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0222b71c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0222b770(void* p) { return true; }

extern "C" bool fn_0222cbc0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0222cc04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222cc10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0222cc1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0222cc28(void* p) { return false; }

extern "C" bool fn_0222cc30(void* p) { return false; }

extern "C" bool fn_0222cc38(void* p) { return true; }

extern "C" bool fn_0222cc40(void* p) { return false; }

extern "C" bool fn_0222cc48(void* p) { return false; }

extern "C" bool fn_0222cc50(void* p) { return true; }

extern "C" bool fn_0222cc5c(void* p) { return false; }

extern "C" bool fn_0222cc64(void* p) { return false; }

extern "C" bool fn_0222cc6c(void* p) { return true; }

extern "C" bool fn_0222cc74(void* p) { return false; }

extern "C" bool fn_0222cc94(void* p) { return false; }

extern "C" bool fn_0222ce2c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488eb0, data_10488eac, data_1005c338, Token,
                            data_10485ed4, data_10486d3c, data_1005c328, Token, data_10485ed0,
                            data_10486d38, data_1005c318);

extern "C" bool fn_0222ce34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
