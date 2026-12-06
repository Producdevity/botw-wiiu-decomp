#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000cc68[];

extern "C" void* fn_02076118(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000cc68;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02076184(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020761d8(void*, void*) { return true; }

extern "C" void fn_020761e0(void* p) { *((unsigned char*)p + 16) = 1; }

typedef signed char s8;

typedef int s32;

extern "C" int fn_02a19f40(void*);

extern "C" void* data_10463748;

namespace {
struct Vtable {
    char unknown_0[0x104];
    s32 (*slot_104)(void*);
};
struct VtableFlagOwner {
    char unknown_0[0xC];
    Vtable* vtable;
    s8 flag;
};
} // namespace

extern "C" void fn_020761ec(void* object) {
    if (data_10463748 != 0 && fn_02a19f40(data_10463748) != 0) {
        Vtable* vtable;
        (vtable = static_cast<VtableFlagOwner*>(object)->vtable)->slot_104(object);
        static_cast<VtableFlagOwner*>(object)->flag = 0;
    }
}

extern "C" void fn_0207624c(void*) {}

extern "C" unsigned data_1049b5c0;

extern "C" float data_1049b5c4;

extern "C" float data_1049b5c8;

extern "C" unsigned data_1049b5cc;

extern "C" const float data_1000cc60;

extern "C" const float data_1000cc64;

extern "C" void fn_020762c0() {
    data_1049b5c0 = 0;
    data_1049b5c4 = data_1000cc60;
    data_1049b5c8 = data_1000cc64;
    data_1049b5cc = 0x8004efu;
}

extern "C" bool fn_02076300(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207630c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02076318(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02076324(void*) { return false; }

extern "C" bool fn_0207632c(void*) { return false; }

extern "C" bool fn_02076334(void*) { return true; }

extern "C" bool fn_0207633c(void*) { return false; }

extern "C" bool fn_02076344(void*) { return false; }

extern "C" bool fn_0207634c(void*) { return true; }

extern "C" void fn_02076354(void*) {}

extern "C" void* fn_02076358(void*, void*) { return 0; }

extern "C" int fn_02076360(const void*) { return 0; }

extern "C" bool fn_02076368(void*, void*, void*) { return true; }

extern "C" void* fn_02076370(const void*) { return 0; }

extern "C" bool fn_02076378(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207638c(void*) {}

extern "C" void* fn_02076390(const void*, unsigned int) { return 0; }

extern "C" bool fn_02076398(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486eac, data_10486eb0, data_1000cc3c, Token,
                            data_10485ed4, data_10486d3c, data_1000cc2c, Token, data_10485ed0,
                            data_10486d38, data_1000cc1c);

extern "C" bool fn_020763a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
