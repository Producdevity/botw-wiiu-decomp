#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_020bed3c(void* p) { return (char*)p + 16; }

extern "C" void fn_023572e8(void* context);

extern "C" void fn_020bef98(void* context);

extern "C" void fn_020befb8(void* context) {
    __schedule_barrier();
    fn_023572e8(context);
    fn_020bef98(context);
}

typedef int s32;

typedef float f32;

extern "C" void fn_02357394(int);

extern "C" void fn_0294e104(void*, int, int, float);

extern "C" f32 data_1001678c;

extern "C" void fn_020bf2f4(void** handle) {
    fn_0294e104(*handle, 1, 0, data_1001678c);
    fn_02357394((s32)handle);
}

extern "C" unsigned char data_100167a4[];

extern "C" unsigned char data_10016798[];

extern "C" unsigned char data_100167b0[];

extern "C" unsigned char data_100167bc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02357398(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn020bf33cSelf {
    unsigned char unknown_0[52];
    void* params[4];
};

extern "C" void fn_020bf33c(Fn020bf33cSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_02357398(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100167a4;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10016798;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100167b0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100167bc;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" bool fn_020bf44c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bf458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020bf464(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bf470(void* p) { return false; }

extern "C" bool fn_020bf478(void* p) { return false; }

extern "C" bool fn_020bf480(void* p) { return true; }

extern "C" bool fn_020bf488(void* p) { return false; }

extern "C" bool fn_020bf490(void* p) { return false; }

extern "C" bool fn_020bf498(void* p) { return true; }

extern "C" void* fn_020bf4a4(void*, void*) { return 0; }

extern "C" int fn_020bf4ac(const void*) { return 0; }

extern "C" bool fn_020bf4b4(void* p) { return true; }

extern "C" void* fn_020bf4bc(const void*) { return 0; }

extern "C" bool fn_020bf4c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bf4d8(void*) {}

extern "C" void* fn_020bf4dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bf4e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048736c, data_10487370, data_1001677c, Pointer,
                            data_10487364, data_10487368, data_1001672c, Pointer, data_1048735c,
                            data_10487360, data_1001671c, Token, data_10485ed4, data_10486d3c,
                            data_1001670c, Token, data_10485ed0, data_10486d38, data_100166fc);

extern "C" bool fn_020bf4ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
