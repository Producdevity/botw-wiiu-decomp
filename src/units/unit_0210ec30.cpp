#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/lookup_payload.h"

extern "C" int data_100239f0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0210de0c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0210e1a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0210de0c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100239f0;
    void* member = (char*)storage + 112;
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

extern "C" void fn_0210de70(void* object, unsigned flags);

extern "C" void fn_0210e23c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0210de70, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0210ded4(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100239e8;

namespace {
struct MemberPairBinder {
    char unknown_0[0x70];
    char member_70[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0210e2fc(void* object) {
    Pair pair;

    fn_0210ded4(object);
    pair.second = &data_10263910;
    pair.first = &data_100239e8;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_70, &pair.first);
}

extern "C" bool fn_0210e350(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210e35c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210e368(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210e374(void* p) { return false; }

extern "C" bool fn_0210e37c(void* p) { return false; }

extern "C" bool fn_0210e384(void* p) { return true; }

extern "C" bool fn_0210e38c(void* p) { return false; }

extern "C" bool fn_0210e394(void* p) { return false; }

extern "C" bool fn_0210e39c(void* p) { return true; }

extern "C" void* fn_0210e3a8(void*, void*) { return 0; }

extern "C" int fn_0210e3b0(const void*) { return 0; }

extern "C" bool fn_0210e3b8(void* p) { return true; }

extern "C" void* fn_0210e3c0(const void*) { return 0; }

extern "C" bool fn_0210e3c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210e3dc(void*) {}

extern "C" void* fn_0210e3e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210e3e8(void*, const void*) { return true; }

extern "C" float fn_0210e3f0(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0210da34(void*, const void*);

extern "C" unsigned char data_10023ba0[];

extern "C" void* fn_0210e57c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0210da34(storage, arg);
    *(const void**)((char*)storage + 12) = data_10023ba0;
    return storage;
}

typedef float f32;

extern "C" void fn_0210da9c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10023b90;

extern "C" s32 data_10023b94;

extern "C" void fn_0210e5e4(void* object) {
    fn_0210da9c(object);
    fn_037946f0(object, (s32)&data_10023b94, 1, 0, 0, data_10023b90);
}

extern "C" bool fn_0210e640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210e64c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210e658(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210e664(void*) { return false; }

extern "C" bool fn_0210e66c(void*) { return false; }

extern "C" bool fn_0210e674(void* p) { return true; }

extern "C" bool fn_0210e67c(void* p) { return false; }

extern "C" bool fn_0210e684(void* p) { return false; }

extern "C" bool fn_0210e68c(void*) { return true; }

extern "C" void fn_0210e694(void*) {}

extern "C" void* fn_0210e698(void*, void*) { return 0; }

extern "C" int fn_0210e6a0(const void*) { return 0; }

extern "C" bool fn_0210e6a8(void*, void*, void*) { return true; }

extern "C" void* fn_0210e6b0(const void*) { return 0; }

extern "C" bool fn_0210e6b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210e6cc(void*) {}

extern "C" void* fn_0210e6d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210e6d8(void*, const void*) { return true; }

extern "C" float fn_0210e6e0(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_0210e86c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020f4538, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1049f758;

extern "C" float data_1049f75c;

extern "C" float data_1049f760;

extern "C" unsigned data_1049f764;

extern "C" const float data_10023d64;

extern "C" const float data_10023d68;

extern "C" void fn_0210ec30() {
    data_1049f758 = 0;
    data_1049f75c = data_10023d64;
    data_1049f760 = data_10023d68;
    data_1049f764 = 0x8004efu;
}

extern "C" bool fn_0210ec70(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0210ecb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210ecc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210eccc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210ecd8(void* p) { return false; }

extern "C" bool fn_0210ece0(void* p) { return false; }

extern "C" bool fn_0210ece8(void* p) { return true; }

extern "C" bool fn_0210ecf0(void* p) { return false; }

extern "C" bool fn_0210ecf8(void* p) { return false; }

extern "C" bool fn_0210ed00(void* p) { return true; }

extern "C" void* fn_0210ed0c(void*, void*) { return 0; }

extern "C" int fn_0210ed14(const void*) { return 0; }

extern "C" bool fn_0210ed1c(void* p) { return true; }

extern "C" void* fn_0210ed24(const void*) { return 0; }

extern "C" bool fn_0210ed2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210ed40(void*) {}

extern "C" void* fn_0210ed44(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210eedc(void*, const void*) { return true; }
