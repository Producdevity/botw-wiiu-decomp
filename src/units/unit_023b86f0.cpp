#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023b7c30(const unsigned char*) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b7d74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

typedef float f32;

extern "C" float fn_0344e848(void* p);

extern "C" void* fn_037966a8(void* context);

extern "C" f32 data_1009ef18;

extern "C" f32 fn_023b7e30(void* handle) {
    void* target;

    target = fn_037966a8(*(void**)handle);
    if (target != 0) {
        return fn_0344e848(target);
    }
    return data_1009ef18;
}

extern "C" float fn_023b7dc8(void*, void*);

extern "C" float fn_023b7e30(void*);

extern "C" void fn_023b7e78(void*);

namespace {
struct FlagValueTarget {
    unsigned char unknown_0[0xB];
    unsigned char flags;
    unsigned char unknown_c[0x6C];
    float value_78;
    float value_7c;
    char value_80;
    char value_81;
};
} // namespace

extern "C" void fn_023b7e98(void* self, void* arg) {
    static_cast<FlagValueTarget*>(self)->flags |= 4;
    float first = fn_023b7dc8(self, arg);
    static_cast<FlagValueTarget*>(self)->value_78 = first;
    float second = fn_023b7e30(self);
    static_cast<FlagValueTarget*>(self)->value_7c = second;
    static_cast<FlagValueTarget*>(self)->value_81 = 1;
    fn_023b7e78(self);
    static_cast<FlagValueTarget*>(self)->value_80 = 0;
}

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" void fn_023b825c(void* object) { fn_02c1b6c0(*(void**)object, 0); }

extern "C" bool fn_023b8744(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b8750(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b875c(void* p) { return false; }

extern "C" bool fn_023b8764(void* p) { return false; }

extern "C" bool fn_023b876c(void* p) { return true; }

extern "C" bool fn_023b8774(void* p) { return true; }

extern "C" bool fn_023b877c(void* p) { return false; }

extern "C" bool fn_023b8784(void* p) { return false; }

extern "C" bool fn_023b878c(void* p) { return true; }

extern "C" void* fn_023b8798(void*, void*) { return 0; }

extern "C" int fn_023b87a0(const void*) { return 0; }

extern "C" bool fn_023b87a8(void* p) { return true; }

extern "C" void* fn_023b87b0(const void*) { return 0; }

extern "C" bool fn_023b87b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b87cc(void*) {}

extern "C" void* fn_023b87d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b87d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a668, data_1048a664, data_1009ef08, Token,
                            data_10485ed4, data_10486d3c, data_1009eef8, Token, data_10485ed0,
                            data_10486d38, data_1009eee8);

extern "C" bool fn_023b87e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
