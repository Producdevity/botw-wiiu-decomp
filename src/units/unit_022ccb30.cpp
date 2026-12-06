#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_024211a0(void* object, unsigned flags);

extern "C" void fn_022cc174(void* object, unsigned flags) {
    teardown::destroy<fn_024211a0, 0, 0>(object, flags);
}

extern "C" unsigned char data_10076948[];

extern "C" unsigned char data_10076940[];

extern "C" unsigned char data_10076950[];

extern "C" unsigned char data_1007696c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02421aa8(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn022cc3e4Self {
    unsigned char unknown_0[72];
    void* params[4];
};

extern "C" void fn_022cc3e4(void* object) {
    Fn022cc3e4Self* self = static_cast<Fn022cc3e4Self*>(object);
    SafeString key;
    SafeString* k = &key;
    fn_02421aa8(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10076948;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10076940;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10076950;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007696c;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" void* fn_022cc720(void* p) { return (char*)p + 88; }

extern "C" int fn_022cc4a0(void*, void*);

extern "C" int fn_03191c58(void*);

namespace {
struct MemberCheckOwner {
    char unknown_0[0x58];
    char member[1];
};
} // namespace

extern "C" unsigned char fn_022ccad0(void* object) {
    int result = 1;

    if (fn_03191c58(static_cast<MemberCheckOwner*>(object)->member) != 0 &&
        fn_022cc4a0(object, static_cast<MemberCheckOwner*>(object)->member) == 0) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_022ccba4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ccbb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ccbbc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ccbc8(void* p) { return false; }

extern "C" bool fn_022ccbd0(void* p) { return false; }

extern "C" bool fn_022ccbd8(void* p) { return true; }

extern "C" bool fn_022ccbe0(void* p) { return false; }

extern "C" bool fn_022ccbe8(void* p) { return false; }

extern "C" bool fn_022ccbf0(void* p) { return true; }

extern "C" void* fn_022ccbfc(void*, void*) { return 0; }

extern "C" int fn_022ccc04(const void*) { return 0; }

extern "C" bool fn_022ccc0c(void* p) { return true; }

extern "C" void* fn_022ccc14(const void*) { return 0; }

extern "C" bool fn_022ccc1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ccc30(void*) {}

extern "C" void* fn_022ccc34(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ccc3c(void*, const void*) { return true; }

extern "C" unsigned fn_022ccc4c(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487040, data_1048703c, data_10076930, Pointer,
                            data_10487038, data_10487034, data_10076920, Pointer, data_10485ed4,
                            data_10486d3c, data_100768f0, Pointer, data_10485ed0, data_10486d38,
                            data_100768e0);

extern "C" bool fn_022ccc58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
