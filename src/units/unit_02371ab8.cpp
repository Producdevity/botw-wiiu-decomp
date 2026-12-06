#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b0f69c(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
struct PairedSubobjectOwner {
    char unknown_0[0x4];
    char block_4[0xC];
    char block_10[1];
};
} // namespace

extern "C" void fn_023719e4(void* object, unsigned int flags) {
    if (object != 0) {
        fn_02b0f69c(static_cast<PairedSubobjectOwner*>(object)->block_10, 2);
        fn_030eb73c(static_cast<PairedSubobjectOwner*>(object)->block_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_02371a44() { return 1; }

extern "C" void fn_02b0f82c(int);

extern "C" void fn_02371a5c(int value) { fn_02b0f82c(value + 16); }

extern "C" unsigned char data_100922c4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02371a68(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100922c4;
    }
    fn_030e9d18(self, (char*)self + 672, &key);
}

extern "C" void fn_02b0f8b8(int);

extern "C" void fn_02371aa8(int value) { fn_02b0f8b8(value + 16); }

extern "C" bool fn_02371b18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02371b24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02371b30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02371b3c(void* p) { return false; }

extern "C" bool fn_02371b44(void* p) { return false; }

extern "C" bool fn_02371b4c(void* p) { return true; }

extern "C" bool fn_02371b54(void* p) { return true; }

extern "C" void* fn_02371b60(void*, void*) { return 0; }

extern "C" int fn_02371b68(const void*) { return 0; }

extern "C" bool fn_02371b70(void* p) { return true; }

extern "C" void* fn_02371b78(const void*) { return 0; }

extern "C" bool fn_02371b80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02371b94(void*) {}

extern "C" void* fn_02371b98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02371ba0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a1f0, data_1048a1f4, data_100922b4, Token,
                            data_10485ed4, data_10486d3c, data_100922a4, Token, data_10485ed0,
                            data_10486d38, data_10092294);

extern "C" bool fn_02371ba8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
