#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02140350(void*, const void*);

extern "C" unsigned char data_1002b9f8[];

extern "C" void* fn_02140954(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    fn_02140350(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002b9f8;
    return storage;
}

extern "C" void fn_0214042c(void* object, unsigned flags);

extern "C" void fn_021409b8(void* object, unsigned flags) {
    teardown::destroy<fn_0214042c, 0, 0>(object, flags);
}

namespace {
struct Actor {
    char padding_0[1079];
    unsigned char flag;
};
} // namespace

extern "C" int fn_02140638(void*);

extern "C" int fn_02c19940(void*);

extern "C" int fn_02c1b5c4(void*, int);

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" int fn_02140a0c(void** object) {
    void* actor = *object;
    if (actor == 0) {
        return 0;
    }
    if (fn_02c19940(actor) != 0 || fn_02c1b6c0(actor, 0) != 0 || fn_02c1b5c4(actor, 0) != 0 ||
        ((Actor*)actor)->flag != 0) {
        return 1;
    }
    return fn_02140638(object);
}

extern "C" unsigned data_104a1750;

extern "C" float data_104a1754;

extern "C" float data_104a1758;

extern "C" unsigned data_104a175c;

extern "C" const float data_1002b9e8;

extern "C" const float data_1002b9ec;

extern "C" void fn_02140acc() {
    data_104a1750 = 0;
    data_104a1754 = data_1002b9e8;
    data_104a1758 = data_1002b9ec;
    data_104a175c = 0x8004efu;
}

extern "C" bool fn_02140b0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02140b18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02140b24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02140b30(void*) { return false; }

extern "C" bool fn_02140b38(void*) { return false; }

extern "C" bool fn_02140b40(void* p) { return true; }

extern "C" bool fn_02140b48(void* p) { return false; }

extern "C" bool fn_02140b50(void* p) { return false; }

extern "C" bool fn_02140b58(void*) { return true; }

extern "C" void fn_02140b60(void*) {}

extern "C" void* fn_02140b64(void*, void*) { return 0; }

extern "C" int fn_02140b6c(const void*) { return 0; }

extern "C" bool fn_02140b74(void*, void*, void*) { return true; }

extern "C" void* fn_02140b7c(const void*) { return 0; }

extern "C" bool fn_02140b84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02140b98(void*) {}

extern "C" void* fn_02140b9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02140ba4(void*, const void*) { return true; }

extern "C" unsigned fn_02140bac(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_02140bb8(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }
