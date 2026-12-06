#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0246812c(void*, const void*);

extern "C" unsigned char data_100129cc[];

extern "C" void* fn_02093db0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(284);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0246812c(storage, a);
    *(const void**)((char*)storage + 12) = data_100129cc;
    *(unsigned*)((char*)storage + 280) = 0;
    return storage;
}

struct WindControl;

extern "C" void fn_0246893c(WindControl*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_100129b8;

namespace {
struct MemberBlockOwner {
    char unknown_0[0x118];
    char member_118[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02093ea8(void* object) {
    Pair pair;
    fn_0246893c(static_cast<WindControl*>(object));
    pair.second = &data_10263910;
    pair.first = &data_100129b8;
    fn_030ea03c(object, static_cast<MemberBlockOwner*>(object)->member_118, &pair);
}

extern "C" unsigned data_1049cd44;

extern "C" float data_1049cd48;

extern "C" float data_1049cd4c;

extern "C" unsigned data_1049cd50;

extern "C" const float data_100129c4;

extern "C" const float data_100129c8;

extern "C" void fn_02093f14() {
    data_1049cd44 = 0;
    data_1049cd48 = data_100129c4;
    data_1049cd4c = data_100129c8;
    data_1049cd50 = 0x8004efu;
}

extern "C" bool fn_02093f54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02093f60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02093f6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02093f78(void*) { return false; }

extern "C" bool fn_02093f80(void* p) { return true; }

extern "C" bool fn_02093f88(void* p) { return false; }

extern "C" bool fn_02093f90(void* p) { return false; }

extern "C" void fn_02093f98(void*) {}

extern "C" void* fn_02093f9c(void*, void*) { return 0; }

extern "C" int fn_02093fa4(const void*) { return 0; }

extern "C" bool fn_02093fac(void*, void*, void*) { return true; }

extern "C" void* fn_02093fb4(const void*) { return 0; }

extern "C" bool fn_02093fbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02093fd0(void*) {}

extern "C" void* fn_02093fd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02093fdc(void*, const void*) { return true; }

extern "C" bool fn_02093fec(void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104871d8, data_104871dc, data_100129a8, Pointer,
                            data_104871d0, data_104871d4, data_10012998, Pointer, data_10485ed4,
                            data_10486d3c, data_10012988, Pointer, data_10485ed0, data_10486d38,
                            data_10012978);

extern "C" bool fn_02093ff4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
