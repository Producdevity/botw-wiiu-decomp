#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef float f32;

extern "C" float fn_0344e848(void* p);

extern "C" void* fn_037966a8(void* context);

extern "C" f32 data_1009ed54;

extern "C" f32 fn_023b6e6c(void* handle) {
    void* target;

    target = fn_037966a8(*(void**)handle);
    if (target != 0) {
        return fn_0344e848(target);
    }
    return data_1009ed54;
}

extern "C" void fn_023b6db4(void*);

extern "C" float fn_023b6e04(void*);

extern "C" float fn_023b6e6c(void*);

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct OwnerValueContext {
    void* owner;
    char unknown_4[0x54];
    char member[0x3C];
    f32 value_94;
    f32 value_98;
};
} // namespace

extern "C" void fn_023b6eb4(void* object) {
    fn_023b6db4(object);
    static_cast<OwnerValueContext*>(object)->value_94 = fn_023b6e04(object);
    static_cast<OwnerValueContext*>(object)->value_98 = fn_023b6e6c(object);
    fn_0294f720(static_cast<OwnerValueContext*>(object)->owner, 4,
                static_cast<OwnerValueContext*>(object)->member);
}

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" void fn_023b7518(void* object) { fn_02c1b6c0(*(void**)object, 0); }

extern "C" void fn_023b7524(void* p) { *((unsigned char*)p + 156) = 2; }

extern "C" bool fn_023b7904(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023b7948(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b7954(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b7960(void* p) { return false; }

extern "C" bool fn_023b7968(void* p) { return false; }

extern "C" bool fn_023b7970(void* p) { return true; }

extern "C" bool fn_023b7978(void* p) { return true; }

extern "C" bool fn_023b7980(void* p) { return false; }

extern "C" bool fn_023b7988(void* p) { return false; }

extern "C" bool fn_023b7990(void* p) { return true; }

extern "C" void* fn_023b799c(void*, void*) { return 0; }

extern "C" int fn_023b79a4(const void*) { return 0; }

extern "C" bool fn_023b79ac(void* p) { return true; }

extern "C" void* fn_023b79b4(const void*) { return 0; }

extern "C" bool fn_023b79bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b79d0(void*) {}

extern "C" void* fn_023b79d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b7b6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a660, data_1048a65c, data_1009ed44, Token,
                            data_10485ed4, data_10486d3c, data_1009ed0c, Token, data_10485ed0,
                            data_10486d38, data_1009ecfc);

extern "C" bool fn_023b7b74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
