#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0245ef94(void*, const void*);

extern "C" unsigned char data_100bb290[];

extern "C" void* fn_0245d664(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0245ef94(storage, a);
    *(const void**)((char*)storage + 12) = data_100bb290;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_0245f138(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100bb274;

namespace {
struct SubobjectOwner {
    char unknown_0[0x3C];
    char member;
};
} // namespace

extern "C" void fn_0245da40(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0245f138(object);
    registration.second = &data_10263910;
    registration.first = &data_100bb274;
    fn_030ea23c(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0245dcc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245dccc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245dcd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245dce4(void*) { return false; }

extern "C" bool fn_0245dcec(void*) { return false; }

extern "C" bool fn_0245dcf4(void* p) { return true; }

extern "C" bool fn_0245dcfc(void* p) { return false; }

extern "C" bool fn_0245dd04(void* p) { return false; }

extern "C" bool fn_0245dd0c(void*) { return true; }

extern "C" void fn_0245dd14(void*) {}

extern "C" void* fn_0245dd18(void*, void*) { return 0; }

extern "C" int fn_0245dd20(const void*) { return 0; }

extern "C" bool fn_0245dd28(void*, void*, void*) { return true; }

extern "C" void* fn_0245dd30(const void*) { return 0; }

extern "C" bool fn_0245dd38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245dd4c(void*) {}

extern "C" void* fn_0245dd50(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245dd58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048874c, data_10488750, data_100bb22c, Pointer,
                            data_10488744, data_10488748, data_100bb21c, Pointer, data_104875b8,
                            data_104875bc, data_100bb20c, Token, data_10485ed4, data_10486d3c,
                            data_100bb1fc, Token, data_10485ed0, data_10486d38, data_100bb1ec);

extern "C" bool fn_0245dd60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
