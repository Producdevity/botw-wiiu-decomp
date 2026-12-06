#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032d3558(void*, const void*);

extern "C" unsigned char data_1001848c[];

extern "C" void* fn_020c8b84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_032d3558(storage, a);
    *(const void**)((char*)storage + 12) = data_1001848c;
    *(unsigned*)((char*)storage + 52) = 0;
    return storage;
}

extern "C" void fn_032d3604(void* object, unsigned flags);

extern "C" void fn_020c8bf0(void* object, unsigned flags) {
    teardown::destroy<fn_032d3604, 0, 0>(object, flags);
}

extern "C" void fn_032d44a4(void*);

extern "C" void fn_032e1448(void);

namespace {
struct VtableE8Holder {
    char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_020c8f30(void** holder) {
    fn_032d44a4(holder);
    void* object = *holder;
    if ((reinterpret_cast<int (*)(void*)>(static_cast<VtableE8Holder*>(object)->vtable[265]))(
            object) != 0) {
        fn_032e1448();
    }
}

typedef int s32;

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_032d44e0(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10018478;

extern "C" void fn_020c8f7c(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_032d44e0(object);
    pair.shared = &data_10263910;
    pair.data = &data_10018478;
    fn_030e9d18(object, (char*)object + 0x34, &pair.data);
}

extern "C" unsigned data_1049da40;

extern "C" float data_1049da44;

extern "C" float data_1049da48;

extern "C" unsigned data_1049da4c;

extern "C" const float data_10018484;

extern "C" const float data_10018488;

extern "C" void fn_020c8fd0() {
    data_1049da40 = 0;
    data_1049da44 = data_10018484;
    data_1049da48 = data_10018488;
    data_1049da4c = 0x8004efu;
}

extern "C" bool fn_020c9010(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c901c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c9028(void*) { return false; }

extern "C" bool fn_020c9030(void*) { return false; }

extern "C" bool fn_020c9038(void* p) { return true; }

extern "C" bool fn_020c9040(void* p) { return false; }

extern "C" bool fn_020c9048(void* p) { return false; }

extern "C" bool fn_020c9050(void*) { return true; }

extern "C" void fn_020c9058(void*) {}

extern "C" void* fn_020c905c(void*, void*) { return 0; }

extern "C" int fn_020c9064(const void*) { return 0; }

extern "C" bool fn_020c906c(void*, void*, void*) { return true; }

extern "C" void* fn_020c9074(const void*) { return 0; }

extern "C" bool fn_020c907c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c9090(void*) {}

extern "C" void* fn_020c9094(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c909c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104874e0, data_104874e4, data_10018458, Pointer,
                            data_104874d8, data_104874dc, data_10018448, Pointer, data_10485ed4,
                            data_10486d3c, data_10018438, Pointer, data_10485ed0, data_10486d38,
                            data_10018428);

extern "C" bool fn_020c90a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
