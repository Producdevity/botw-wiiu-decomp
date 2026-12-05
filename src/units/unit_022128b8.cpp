#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221202c(void*, const void*);

extern "C" unsigned char data_10055ab0[];

extern "C" void* fn_0221279c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_0221202c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10055ab0;
    return storage;
}

extern "C" void fn_022120f0(void* object, unsigned flags);

extern "C" void fn_02212800(void* object, unsigned flags) {
    teardown::destroy<fn_022120f0, 0, 0>(object, flags);
}

typedef int s32;

namespace {
struct VirtualObject {
    char padding_0[0xE8];
    void** vtable;
};
} // namespace

extern "C" void fn_0221214c(void*);

extern "C" void fn_032ff5a8(void*, void*);

extern "C" void fn_02212858(void** object) {
    fn_0221214c(object);
    void* owner = *object;
    s32 target = ((s32 (*)(void*))((VirtualObject*)owner)->vtable[265])(owner);
    if (target != 0) {
        fn_032ff5a8((void*)(target + 8), (char*)object + 0x24);
    }
}

extern "C" unsigned data_104ace3c;

extern "C" float data_104ace40;

extern "C" float data_104ace44;

extern "C" unsigned data_104ace48;

extern "C" const float data_10055aa8;

extern "C" const float data_10055aac;

extern "C" void fn_022128b8() {
    data_104ace3c = 0;
    data_104ace40 = data_10055aa8;
    data_104ace44 = data_10055aac;
    data_104ace48 = 0x8004efu;
}

extern "C" bool fn_022128f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02212904(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02212910(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221291c(void*) { return false; }

extern "C" bool fn_02212924(void*) { return false; }

extern "C" bool fn_0221292c(void* p) { return true; }

extern "C" bool fn_02212934(void* p) { return false; }

extern "C" bool fn_0221293c(void* p) { return false; }

extern "C" bool fn_02212944(void*) { return true; }

extern "C" void fn_0221294c(void*) {}

extern "C" void* fn_02212950(void*, void*) { return 0; }

extern "C" int fn_02212958(const void*) { return 0; }

extern "C" bool fn_02212960(void*, void*, void*) { return true; }

extern "C" void* fn_02212968(const void*) { return 0; }

extern "C" bool fn_02212970(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02212984(void*) {}

extern "C" void* fn_02212988(const void*, unsigned int) { return 0; }

extern "C" bool fn_02212990(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488c10, data_10488c14, data_10055a98, Pointer,
                            data_10488c08, data_10488c0c, data_10055a88, Pointer, data_10485ed4,
                            data_10486d3c, data_10055a78, Pointer, data_10485ed0, data_10486d38,
                            data_10055a68);

extern "C" bool fn_02212998(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
