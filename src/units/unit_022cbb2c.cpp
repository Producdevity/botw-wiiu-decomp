#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022cab04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

namespace {
struct TargetPoseOwner {
    void* target;
    char unknown_4[0x60];
    char position[0x10];
    float scale;
};
} // namespace

extern "C" void fn_03448a5c(void*, int);

extern "C" int fn_0344a2d0(void*, int*);

extern "C" int fn_0344a2fc(void*, void*);

extern "C" void fn_0344a37c(void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" int data_10549de8;

extern "C" void fn_022cb8e8(void* object) {
    void* handle = fn_037966a8(static_cast<TargetPoseOwner*>(object)->target);
    if (handle != 0) {
        fn_0344a2fc(handle, static_cast<TargetPoseOwner*>(object)->position);
        fn_0344a37c(handle, static_cast<TargetPoseOwner*>(object)->scale);
        fn_03448a5c(handle, 1);
        fn_0344a2d0(handle, &data_10549de8);
    }
}

extern "C" unsigned char data_100765f4[];

extern "C" unsigned char data_10076600[];

extern "C" unsigned char data_10076610[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_022cb95c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10076600;
            key.string = (const char*)data_100765f4;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10076610;
    }
    last_ref = key_ref;
    fn_030ea0cc(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_022cbb80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022cbb8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022cbb98(void* p) { return false; }

extern "C" bool fn_022cbba0(void* p) { return false; }

extern "C" bool fn_022cbba8(void* p) { return true; }

extern "C" bool fn_022cbbb0(void* p) { return false; }

extern "C" bool fn_022cbbb8(void* p) { return false; }

extern "C" bool fn_022cbbc0(void* p) { return true; }

extern "C" void* fn_022cbbcc(void*, void*) { return 0; }

extern "C" int fn_022cbbd4(const void*) { return 0; }

extern "C" bool fn_022cbbdc(void* p) { return true; }

extern "C" void* fn_022cbbe4(const void*) { return 0; }

extern "C" bool fn_022cbbec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022cbc00(void*) {}

extern "C" void* fn_022cbc04(const void*, unsigned int) { return 0; }

extern "C" bool fn_022cbc0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048989c, data_10489898, data_100765ac, Token,
                            data_10485ed4, data_10486d3c, data_1007659c, Token, data_10485ed0,
                            data_10486d38, data_1007658c);

extern "C" bool fn_022cbc14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
