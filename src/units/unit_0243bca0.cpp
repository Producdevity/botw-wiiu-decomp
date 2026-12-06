#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0243bae4(void* p) { return (char*)p + 220; }

extern "C" int data_100b544c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02437f54(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0243baec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02437f54(storage, a);
    *(const void**)((char*)storage + 12) = &data_100b544c;
    void* member = (char*)storage + 96;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0243bb80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0243bbdc(void* p) { return true; }

namespace {
struct Vtable {
    char unknown_0[0x1C];
    int (*method_1c)(void*);
};

struct VirtualValueSource {
    char unknown_0[0x60];
    int value_60;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_02438238(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_100b542c;

extern "C" void fn_0243bbe4(void* self) {
    long mode = 1;
    fn_02438238(self);
    static_cast<VirtualValueSource*>(self)->vtable->method_1c(
        &static_cast<VirtualValueSource*>(self)->value_60);
    fn_037946f0(self, static_cast<VirtualValueSource*>(self)->value_60, mode, 0, 0, data_100b542c);
}

extern "C" unsigned data_104c74d4;

extern "C" float data_104c74d8;

extern "C" float data_104c74dc;

extern "C" unsigned data_104c74e0;

extern "C" const float data_100b5438;

extern "C" const float data_100b543c;

extern "C" void fn_0243bca0() {
    data_104c74d4 = 0;
    data_104c74d8 = data_100b5438;
    data_104c74dc = data_100b543c;
    data_104c74e0 = 0x8004efu;
}

extern "C" bool fn_0243bce0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0243bcec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0243bcf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0243bd04(void* p) { return false; }

extern "C" bool fn_0243bd0c(void* p) { return false; }

extern "C" bool fn_0243bd14(void* p) { return true; }

extern "C" bool fn_0243bd1c(void* p) { return false; }

extern "C" bool fn_0243bd24(void* p) { return false; }

extern "C" bool fn_0243bd2c(void* p) { return true; }

extern "C" void* fn_0243bd38(void*, void*) { return 0; }

extern "C" int fn_0243bd40(const void*) { return 0; }

extern "C" bool fn_0243bd48(void* p) { return true; }

extern "C" void* fn_0243bd50(const void*) { return 0; }

extern "C" bool fn_0243bd58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0243bd6c(void*) {}

extern "C" void* fn_0243bd70(const void*, unsigned int) { return 0; }

extern "C" bool fn_0243bd78(void*, const void*) { return true; }

extern "C" bool fn_0243bde4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ad88, data_1048ad84, data_100b541c, Pointer,
                            data_10489210, data_1048920c, data_100b540c, Pointer, data_10487130,
                            data_10487158, data_100b53fc, Token, data_10485ed4, data_10486d3c,
                            data_100b53ec, Token, data_10485ed0, data_10486d38, data_100b53dc);

extern "C" bool fn_0243bdec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
