#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02357934(void*, const void*);

extern "C" unsigned char data_1003490c[];

extern "C" void* fn_0216e6e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02357934(storage, a);
    *(const void**)((char*)storage + 12) = data_1003490c;
    *(unsigned*)((char*)storage + 120) = 0;
    *(unsigned*)((char*)storage + 124) = 0;
    return storage;
}

extern "C" void fn_02357a28(void* object, unsigned flags);

extern "C" void fn_0216e754(void* object, unsigned flags) {
    teardown::destroy<fn_02357a28, 0, 0>(object, flags);
}

extern "C" void fn_023587f4(void* context);

extern "C" void fn_0216e7ac(void* context);

extern "C" void fn_0216eb9c(void* context) {
    __schedule_barrier();
    fn_023587f4(context);
    fn_0216e7ac(context);
}

extern "C" unsigned char data_100348f4[];

extern "C" unsigned char data_100348ec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02358bdc(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_0216ec64(void* self) {
    SafeString key;
    if (true) {
        fn_02358bdc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100348f4;
        fn_030e9c7c(self, (char*)self + 120, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100348ec;
    }
    fn_030e9c7c(self, (char*)self + 124, &key);
}

extern "C" bool fn_0216ef08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216ef14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216ef20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216ef2c(void*) { return false; }

extern "C" bool fn_0216ef34(void*) { return false; }

extern "C" bool fn_0216ef3c(void* p) { return true; }

extern "C" bool fn_0216ef44(void* p) { return false; }

extern "C" bool fn_0216ef4c(void* p) { return false; }

extern "C" bool fn_0216ef54(void*) { return true; }

extern "C" void fn_0216ef5c(void*) {}

extern "C" void* fn_0216ef60(void*, void*) { return 0; }

extern "C" int fn_0216ef68(const void*) { return 0; }

extern "C" bool fn_0216ef70(void*, void*, void*) { return true; }

extern "C" void* fn_0216ef78(const void*) { return 0; }

extern "C" bool fn_0216ef80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216ef94(void*) {}

extern "C" void* fn_0216ef98(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216efa0(void*, const void*) { return true; }

extern "C" bool fn_0216efa8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487fd4, data_10487fd8, data_10034880, Pointer,
                            data_10487fcc, data_10487fd0, data_10034870, Pointer, data_10485ed4,
                            data_10486d3c, data_10034860, Pointer, data_10485ed0, data_10486d38,
                            data_10034850);

extern "C" bool fn_0216efb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
