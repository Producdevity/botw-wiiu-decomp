#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0211ba28(void*, const void*);

extern "C" unsigned char data_10010fc0[];

extern "C" void* fn_0208baf8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(216);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0211ba28(storage, a);
    *(const void**)((char*)storage + 12) = data_10010fc0;
    *(unsigned char*)((char*)storage + 212) = 0;
    return storage;
}

extern "C" void fn_0211bb00(void* object, unsigned flags);

extern "C" void fn_0208bb64(void* object, unsigned flags) {
    teardown::destroy<fn_0211bb00, 0, 0>(object, flags);
}

typedef signed char s8;

extern "C" void fn_0211bd20(void*);

extern "C" void fn_0344bac4(void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct HandleFlagOwner {
    void* handle;
    char unknown_4[0xD0];
    s8 flag;
};
} // namespace

extern "C" void fn_0208bc3c(void* object) {
    HandleFlagOwner* self = static_cast<HandleFlagOwner*>(object);
    void* target;

    fn_0211bd20(self);
    self->flag = 0;
    target = fn_037966a8(self->handle);
    if (target != 0) {
        fn_0344bac4(target);
    }
}

extern "C" bool fn_0208bde4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0208bdf0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0208bdfc(void*) { return false; }

extern "C" bool fn_0208be04(void*) { return false; }

extern "C" bool fn_0208be0c(void* p) { return true; }

extern "C" bool fn_0208be14(void* p) { return false; }

extern "C" bool fn_0208be1c(void* p) { return false; }

extern "C" bool fn_0208be24(void*) { return true; }

extern "C" void fn_0208be2c(void*) {}

extern "C" void* fn_0208be30(void*, void*) { return 0; }

extern "C" int fn_0208be38(const void*) { return 0; }

extern "C" bool fn_0208be40(void*, void*, void*) { return true; }

extern "C" void* fn_0208be48(const void*) { return 0; }

extern "C" bool fn_0208be50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0208be64(void*) {}

extern "C" void* fn_0208be68(const void*, unsigned int) { return 0; }

extern "C" bool fn_0208be70(void*, const void*) { return true; }

extern "C" unsigned fn_0208be78(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" bool fn_0208be84(void* p) { return *(int*)((char*)p + 140) == 1; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487114, data_10487118, data_10010f9c, Pointer,
                            data_1048710c, data_10487110, data_10010f8c, Pointer, data_10487104,
                            data_10487108, data_10010f7c, Token, data_10485ed4, data_10486d3c,
                            data_10010f6c, Token, data_10485ed0, data_10486d38, data_10010f5c);

extern "C" bool fn_0208be98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
