#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10025e9c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_03261350(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021188ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_03261350(storage, a);
    *(const void**)((char*)storage + 12) = &data_10025e9c;
    void* member = (char*)storage + 140;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

typedef int s32;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_032613e4(void*);

extern "C" s32 data_10025e88;

namespace {
struct MemberPairBinder {
    char unknown_0[0x8C];
    char member_8c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021189bc(void* object) {
    Pair pair;

    fn_032613e4(object);
    pair.second = &data_10263910;
    pair.first = &data_10025e88;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_8c, &pair.first);
}

extern "C" unsigned data_1049fb60;

extern "C" float data_1049fb64;

extern "C" float data_1049fb68;

extern "C" unsigned data_1049fb6c;

extern "C" const float data_10025e94;

extern "C" const float data_10025e98;

extern "C" void fn_02118b58() {
    data_1049fb60 = 0;
    data_1049fb64 = data_10025e94;
    data_1049fb68 = data_10025e98;
    data_1049fb6c = 0x8004efu;
}

extern "C" bool fn_02118b98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02118ba4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02118bb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02118bbc(void* p) { return false; }

extern "C" bool fn_02118bc4(void* p) { return false; }

extern "C" bool fn_02118bcc(void* p) { return true; }

extern "C" bool fn_02118bd4(void* p) { return true; }

extern "C" bool fn_02118bdc(void* p) { return false; }

extern "C" bool fn_02118be4(void* p) { return false; }

extern "C" bool fn_02118bec(void* p) { return true; }

extern "C" void* fn_02118bf8(void*, void*) { return 0; }

extern "C" int fn_02118c00(const void*) { return 0; }

extern "C" bool fn_02118c08(void* p) { return true; }

extern "C" void* fn_02118c10(const void*) { return 0; }

extern "C" bool fn_02118c18(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02118c2c(void*) {}

extern "C" void* fn_02118c30(const void*, unsigned int) { return 0; }

extern "C" bool fn_02118c38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a20, data_10487a24, data_10025e78, Pointer,
                            data_104879f8, data_104879fc, data_10025e68, Pointer, data_10485ed4,
                            data_10486d3c, data_10025e48, Pointer, data_10485ed0, data_10486d38,
                            data_10025e38);

extern "C" bool fn_02118c40(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
