#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" unsigned char data_100583c4[];

extern "C" unsigned char data_100583d0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0221b388(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100583c4;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100583d0;
    }
    fn_030ea284(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104ad578;

extern "C" float data_104ad57c;

extern "C" float data_104ad580;

extern "C" unsigned data_104ad584;

extern "C" const float data_100583e0;

extern "C" const float data_100583e4;

extern "C" void fn_0221b3fc() {
    data_104ad578 = 0;
    data_104ad57c = data_100583e0;
    data_104ad580 = data_100583e4;
    data_104ad584 = 0x8004efu;
}

extern "C" bool fn_0221b43c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221b448(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221b454(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221b460(void* p) { return false; }

extern "C" bool fn_0221b468(void* p) { return false; }

extern "C" bool fn_0221b470(void* p) { return true; }

extern "C" bool fn_0221b478(void* p) { return false; }

extern "C" bool fn_0221b480(void* p) { return false; }

extern "C" bool fn_0221b488(void* p) { return true; }

extern "C" void* fn_0221b494(void*, void*) { return 0; }

extern "C" int fn_0221b49c(const void*) { return 0; }

extern "C" bool fn_0221b4a4(void* p) { return true; }

extern "C" void* fn_0221b4ac(const void*) { return 0; }

extern "C" bool fn_0221b4b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221b4c8(void*) {}

extern "C" void* fn_0221b4cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221b4d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_100583a8, Pointer,
                               data_10487b50, data_10488778, data_10058378, Pointer, data_10485ecc,
                               data_10487120, data_10058308);

extern "C" bool fn_0221b554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x1C), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0221b610(void* object, unsigned flags) { destroy(object, flags); }
