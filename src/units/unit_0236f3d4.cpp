#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0236ee40(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023455c0(void*, const void*);

extern "C" unsigned char data_10091790[];

extern "C" void* fn_0236ee94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023455c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10091790;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10091784;

extern "C" s32 data_10091788;

extern "C" void fn_0236eef8(void* object, void* value) {
    fn_02345624(object, value);
    fn_037946f0(object, (s32)&data_10091788, 0, 0, 0, data_10091784);
}

extern "C" bool fn_0236ef48(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0236ef54(void*) { return false; }

extern "C" bool fn_0236ef5c(void*) { return false; }

extern "C" bool fn_0236ef64(void* p) { return true; }

extern "C" bool fn_0236ef6c(void*, void*) { return true; }

extern "C" bool fn_0236ef74(void* p) { return false; }

extern "C" bool fn_0236ef7c(void* p) { return false; }

extern "C" bool fn_0236ef84(void*) { return true; }

extern "C" void fn_0236ef8c(void*) {}

extern "C" void* fn_0236ef90(void*, void*) { return 0; }

extern "C" int fn_0236ef98(const void*) { return 0; }

extern "C" bool fn_0236efa0(void*, void*, void*) { return true; }

extern "C" void* fn_0236efa8(const void*) { return 0; }

extern "C" bool fn_0236efb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236efc4(void*) {}

extern "C" void* fn_0236efc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236efd0(void*, const void*) { return true; }

extern "C" bool fn_0236f1a8(void* p) { return false; }

extern "C" void fn_0236f1b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100918e4[];

extern "C" void* fn_0236f204(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100918e4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" unsigned char data_100918c8[];

extern "C" unsigned char data_100918d0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0236f360(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100918c8;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100918d0;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_0236f428(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236f434(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236f440(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236f44c(void*) { return false; }

extern "C" bool fn_0236f454(void*) { return false; }

extern "C" bool fn_0236f45c(void* p) { return true; }

extern "C" bool fn_0236f464(void*, void*) { return true; }

extern "C" void fn_0236f46c(void*) {}

extern "C" bool fn_0236f470(void* p) { return false; }

extern "C" bool fn_0236f478(void* p) { return false; }

extern "C" bool fn_0236f480(void*) { return true; }

extern "C" void fn_0236f488(void*) {}

extern "C" void* fn_0236f48c(void*, void*) { return 0; }

extern "C" int fn_0236f494(const void*) { return 0; }

extern "C" bool fn_0236f49c(void*, void*, void*) { return true; }

extern "C" void* fn_0236f4a4(const void*) { return 0; }

extern "C" bool fn_0236f4ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236f4c0(void*) {}

extern "C" void* fn_0236f4c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236f4d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a1d0, data_1048a1d4, data_100918b0, Token,
                            data_10485ed4, data_10486d3c, data_100918a0, Token, data_10485ed0,
                            data_10486d38, data_10091890);

extern "C" bool fn_0236f4d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
