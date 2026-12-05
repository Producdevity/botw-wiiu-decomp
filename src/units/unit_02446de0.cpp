#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0244682c(void*, const void*);

extern "C" unsigned char data_100b6f1c[];

extern "C" void* fn_024464fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_0244682c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b6f1c;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_0244694c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100b6f10;

extern "C" s32 data_100b6f14;

extern "C" void fn_02446560(void* object) {
    fn_0244694c(object);
    fn_037946f0(object, (s32)&data_100b6f14, 1, 0, 0, data_100b6f10);
}

extern "C" bool fn_024465b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024465bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024465c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024465d4(void*) { return false; }

extern "C" bool fn_024465dc(void*) { return false; }

extern "C" bool fn_024465e4(void* p) { return true; }

extern "C" bool fn_024465ec(void*, void*) { return true; }

extern "C" bool fn_024465f4(void* p) { return false; }

extern "C" bool fn_024465fc(void* p) { return false; }

extern "C" bool fn_02446604(void*) { return true; }

extern "C" void fn_0244660c(void*) {}

extern "C" void* fn_02446610(void*, void*) { return 0; }

extern "C" int fn_02446618(const void*) { return 0; }

extern "C" bool fn_02446620(void*, void*, void*) { return true; }

extern "C" void* fn_02446628(const void*) { return 0; }

extern "C" bool fn_02446630(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02446644(void*) {}

extern "C" void* fn_02446648(const void*, unsigned int) { return 0; }

extern "C" bool fn_02446650(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024467d8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_100b7078[];

extern "C" unsigned char data_100b7080[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_024468d0(void* self) {
    SafeString key;
    if (true) {
        fn_023fea2c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b7078;
        fn_030e9b44(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b7080;
    }
    fn_030e9b44(self, (char*)self + 28, &key);
}

extern "C" bool fn_02446a5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02446a68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02446a74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02446a80(void* p) { return false; }

extern "C" bool fn_02446a88(void* p) { return false; }

extern "C" bool fn_02446a90(void* p) { return true; }

extern "C" bool fn_02446a98(void* p) { return true; }

extern "C" bool fn_02446aa0(void* p) { return false; }

extern "C" bool fn_02446aa8(void* p) { return false; }

extern "C" bool fn_02446ab0(void* p) { return true; }

extern "C" void* fn_02446abc(void*, void*) { return 0; }

extern "C" int fn_02446ac4(const void*) { return 0; }

extern "C" bool fn_02446acc(void* p) { return true; }

extern "C" void* fn_02446ad4(const void*) { return 0; }

extern "C" bool fn_02446adc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02446af0(void*) {}

extern "C" void* fn_02446af4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02446afc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104876f0, data_104876f4, data_100b7060, Pointer,
                            data_10487388, data_10487384, data_100b7050, Pointer, data_10487130,
                            data_10487158, data_100b7040, Token, data_10485ed4, data_10486d3c,
                            data_100b7030, Token, data_10485ed0, data_10486d38, data_100b7020);

extern "C" bool fn_02446b04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02446c44(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b71e0[];

extern "C" void* fn_02446c98(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b71e0;
    return storage;
}

extern "C" void fn_02446cfc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02446d50(void*, void*) { return true; }

extern "C" void fn_02446dd8(void*) {}

extern "C" bool fn_02446ff4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02447000(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244700c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02447018(void*) { return false; }

extern "C" bool fn_02447020(void*) { return false; }

extern "C" bool fn_02447028(void* p) { return true; }

extern "C" bool fn_02447030(void* p) { return false; }

extern "C" bool fn_02447038(void* p) { return false; }

extern "C" bool fn_02447040(void*) { return true; }

extern "C" void fn_02447048(void*) {}

extern "C" void* fn_0244704c(void*, void*) { return 0; }

extern "C" int fn_02447054(const void*) { return 0; }

extern "C" bool fn_0244705c(void*, void*, void*) { return true; }

extern "C" void* fn_02447064(const void*) { return 0; }

extern "C" bool fn_0244706c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02447080(void*) {}

extern "C" void* fn_02447084(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244708c(void*, const void*) { return true; }
