#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02203a54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02203aa8(void* p) { return true; }

extern "C" void fn_02203ab0(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_02203f40(void*);

struct Owner;

extern "C" bool fn_02953498(void*, int, int, int, int);

extern "C" void fn_022040c0(struct Owner** handle) {
    if (fn_02953498(*handle, 0x47, 0, 0, 0) != 0) {
        fn_02203f40(handle);
    }
}

extern "C" bool fn_0220442c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02204470(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220447c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02204488(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02204494(void* p) { return false; }

extern "C" bool fn_0220449c(void* p) { return false; }

extern "C" bool fn_022044a4(void* p) { return true; }

extern "C" bool fn_022044ac(void* p) { return false; }

extern "C" bool fn_022044b4(void* p) { return false; }

extern "C" bool fn_022044bc(void* p) { return true; }

extern "C" void* fn_022044c8(void*, void*) { return 0; }

extern "C" int fn_022044d0(const void*) { return 0; }

extern "C" bool fn_022044d8(void* p) { return true; }

extern "C" void* fn_022044e0(const void*) { return 0; }

extern "C" bool fn_022044e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022044fc(void*) {}

extern "C" void* fn_02204500(const void*, unsigned int) { return 0; }

extern "C" bool fn_02204698(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488ab0, data_10488aac, data_10052400, Token,
                            data_10485ed4, data_10486d3c, data_100523f0, Token, data_10485ed0,
                            data_10486d38, data_100523e0);

extern "C" bool fn_022046a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
