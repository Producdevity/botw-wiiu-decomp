#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0226c7b4(void*, const void*);

extern "C" unsigned char data_10069f2c[];

extern "C" const float data_10069ef0;

extern "C" void* fn_02277db4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0226c7b4(storage, arg);
    *(const void**)((char*)storage + 12) = data_10069f2c;
    *(float*)((char*)storage + 20) = data_10069ef0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_0226c824(void*, void*);

extern "C" void fn_0308e6d0(void*);

extern "C" s32 data_10009d0c;

namespace {
struct Layout {
    char padding_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_02277e30(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_10009d0c;
        fn_0226c824(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char data_10069f10[];

extern "C" unsigned char data_10069f08[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0226ca64(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02277fc0(void* self) {
    SafeString key;
    if (true) {
        fn_0226ca64(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10069f10;
        fn_030e9b44(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10069f08;
    }
    fn_030e9d18(self, (char*)self + 28, &key);
}

extern "C" bool fn_0227826c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02278278(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02278284(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02278290(void* p) { return false; }

extern "C" bool fn_02278298(void* p) { return false; }

extern "C" bool fn_022782a0(void* p) { return true; }

extern "C" bool fn_022782a8(void* p) { return false; }

extern "C" bool fn_022782b0(void* p) { return false; }

extern "C" bool fn_022782b8(void* p) { return true; }

extern "C" void* fn_022782c4(void*, void*) { return 0; }

extern "C" int fn_022782cc(const void*) { return 0; }

extern "C" bool fn_022782d4(void* p) { return true; }

extern "C" void* fn_022782dc(const void*) { return 0; }

extern "C" bool fn_022782e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022782f8(void*) {}

extern "C" void* fn_022782fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02278304(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048935c, data_10489360, data_10069ee0, Pointer,
                            data_1048926c, data_10489270, data_10069ed0, Pointer, data_10485ed4,
                            data_10486d3c, data_10069ec0, Pointer, data_10485ed0, data_10486d38,
                            data_10069eb0);

extern "C" bool fn_0227830c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
