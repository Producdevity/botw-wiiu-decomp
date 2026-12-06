#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023c2868(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023c28bc(void* p) { return true; }

extern "C" unsigned char data_100a1114[];

extern "C" unsigned char data_100a1124[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_023c2ef4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a1114;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a1124;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" void fn_0339a0c4(void* owner);

extern "C" void fn_0339a1a0(void* owner);

extern "C" void fn_0339a080(void* owner);

namespace {
struct OwnerFlagContext {
    void* owner;
    char unknown_4[0x10];
    unsigned char* flag;
};
} // namespace

extern "C" void fn_023c2f68(void* object) {
    void* owner = static_cast<OwnerFlagContext*>(object)->owner;
    if (*static_cast<OwnerFlagContext*>(object)->flag != 0) {
        fn_0339a0c4(owner);
        fn_0339a1a0(static_cast<OwnerFlagContext*>(object)->owner);
        return;
    }
    fn_0339a080(owner);
}

extern "C" bool fn_023c31f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023c3200(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023c320c(void* p) { return false; }

extern "C" bool fn_023c3214(void* p) { return false; }

extern "C" bool fn_023c321c(void* p) { return true; }

extern "C" bool fn_023c3224(void* p) { return false; }

extern "C" bool fn_023c322c(void* p) { return false; }

extern "C" bool fn_023c3234(void* p) { return true; }

extern "C" void* fn_023c3240(void*, void*) { return 0; }

extern "C" int fn_023c3248(const void*) { return 0; }

extern "C" bool fn_023c3250(void* p) { return true; }

extern "C" void* fn_023c3258(const void*) { return 0; }

extern "C" bool fn_023c3260(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c3274(void*) {}

extern "C" void* fn_023c3278(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c3280(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6ec, data_1048a6f0, data_100a108c, Token,
                            data_10485ed4, data_10486d3c, data_100a106c, Token, data_10485ed0,
                            data_10486d38, data_100a105c);

extern "C" bool fn_023c3288(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
