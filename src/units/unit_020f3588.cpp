#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_024021d8(void*);

extern "C" void fn_030ea2cc(void*);

namespace {
struct VtableCHolder {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_020f2a8c(void* object) {
    fn_024021d8(object);
    if ((reinterpret_cast<s32 (*)(void*)>(static_cast<VtableCHolder*>(object)->vtable[69]))(
            object) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" void fn_02402278(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1001e888;

extern "C" void fn_020f2b3c(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_02402278(object);
    pair.shared = &data_10263910;
    pair.data = &data_1001e888;
    fn_030e9aa8(object, (char*)object + 0x18, &pair.data);
}

extern "C" bool fn_020f2b90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f2b9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f2ba8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f2bb4(void* p) { return false; }

extern "C" bool fn_020f2bbc(void* p) { return false; }

extern "C" bool fn_020f2bc4(void* p) { return true; }

extern "C" bool fn_020f2bcc(void* p) { return false; }

extern "C" bool fn_020f2bd4(void* p) { return false; }

extern "C" bool fn_020f2bdc(void* p) { return true; }

extern "C" void* fn_020f2be8(void*, void*) { return 0; }

extern "C" int fn_020f2bf0(const void*) { return 0; }

extern "C" bool fn_020f2bf8(void* p) { return true; }

extern "C" void* fn_020f2c00(const void*) { return 0; }

extern "C" bool fn_020f2c08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f2c1c(void*) {}

extern "C" void* fn_020f2c20(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f2c28(void*, const void*) { return true; }

extern "C" bool fn_020f2e48(void* p) { return true; }

extern "C" void* fn_020f2e50(void* p) { return (char*)p + 32; }

extern "C" bool fn_020f35dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f35e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f35f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f3600(void* p) { return false; }

extern "C" bool fn_020f3608(void* p) { return false; }

extern "C" bool fn_020f3610(void* p) { return true; }

extern "C" bool fn_020f3618(void* p) { return false; }

extern "C" bool fn_020f3620(void* p) { return false; }

extern "C" bool fn_020f3628(void* p) { return true; }

extern "C" void* fn_020f3634(void*, void*) { return 0; }

extern "C" int fn_020f363c(const void*) { return 0; }

extern "C" bool fn_020f3644(void* p) { return true; }

extern "C" void* fn_020f364c(const void*) { return 0; }

extern "C" bool fn_020f3654(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f3668(void*) {}

extern "C" void* fn_020f366c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f3674(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048776c, data_10487768, data_1001ea18, Pointer,
                            data_10487764, data_10487760, data_1001e9e0, Pointer, data_1048775c,
                            data_10487758, data_1001e9d0, Token, data_10485ed4, data_10486d3c,
                            data_1001e9c0, Token, data_10485ed0, data_10486d38, data_1001e9b0);

extern "C" bool fn_020f36e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
