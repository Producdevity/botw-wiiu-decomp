#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b3b9e0(void* object, unsigned flags);

extern "C" void fn_020c5aa4(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_022ed53c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b3b9e0(static_cast<unsigned char*>(object) + 68, 2);
        fn_020c5aa4(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

namespace {
struct VirtualObject {
    char unknown_0[0xE8];
    void** vtable;
};
} // namespace

extern "C" void fn_020c5b04(void*);

extern "C" void fn_02b3ba3c(void*, void*);

extern "C" void fn_034679dc(void);

extern "C" void fn_022ed6fc(void** object) {
    void* owner = *object;
    if (((s32 (*)(void*))((VirtualObject*)owner)->vtable[91])(owner) != 0) {
        fn_034679dc();
    }
    fn_02b3ba3c((char*)object + 0x44, *object);
    fn_020c5b04(object);
}

extern "C" void fn_020c5b08(void*);

extern "C" void fn_02b3b9f4(void*, void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1007b05c;

extern "C" void fn_022ed758(void* object) {
    struct {
        const void* first;
        const void* second;
    } pair;

    fn_020c5b08(object);
    pair.second = &data_10263910;
    pair.first = &data_1007b05c;
    fn_030e9be0(object, (char*)object + 0x40, &pair.first);
    fn_02b3b9f4((char*)object + 0x44, object);
}

extern "C" bool fn_022edb08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022edb14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022edb20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022edb2c(void* p) { return false; }

extern "C" bool fn_022edb34(void* p) { return false; }

extern "C" bool fn_022edb3c(void* p) { return true; }

extern "C" bool fn_022edb44(void* p) { return false; }

extern "C" bool fn_022edb4c(void* p) { return false; }

extern "C" bool fn_022edb54(void* p) { return true; }

extern "C" void* fn_022edb60(void*, void*) { return 0; }

extern "C" int fn_022edb68(const void*) { return 0; }

extern "C" bool fn_022edb70(void* p) { return true; }

extern "C" void* fn_022edb78(const void*) { return 0; }

extern "C" bool fn_022edb80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022edb94(void*) {}

extern "C" void* fn_022edb98(const void*, unsigned int) { return 0; }

extern "C" bool fn_022edba0(void*, const void*) { return true; }

extern "C" unsigned fn_022edba8(void* p) { return *(unsigned*)((char*)p + 48); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489a04, data_10489a00, data_1007b040, Pointer,
                            data_104873cc, data_104873d0, data_1007b030, Pointer, data_104873c4,
                            data_104873c8, data_1007b020, Token, data_10485ed4, data_10486d3c,
                            data_1007b010, Token, data_10485ed0, data_10486d38, data_1007b000);

extern "C" bool fn_022edbb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
