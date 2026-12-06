#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d069ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d06a00(void* p) { return false; }

extern "C" bool fn_02d06a08(void*, void*) { return true; }

namespace {
struct OwnerModeContext {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344a898(void*, void*);

extern "C" void fn_02d0897c(void* context) {
    void* state = fn_037966a8(static_cast<OwnerModeContext*>(context)->owner);
    if (state) {
        unsigned mode = 1;
        fn_0344a898(state, &mode);
    }
}

extern "C" unsigned char data_101df9e0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02d089b8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101df9e0;
    }
    fn_030e9be0(self, (char*)self + 52, &key);
}

extern "C" bool fn_02d08d2c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02d08d38(void* p) { return false; }

extern "C" bool fn_02d08d40(void* p) { return false; }

extern "C" bool fn_02d08d48(void* p) { return true; }

extern "C" bool fn_02d08d50(void* p) { return false; }

extern "C" bool fn_02d08d58(void* p) { return false; }

extern "C" bool fn_02d08d60(void* p) { return true; }

extern "C" int fn_02d08d78(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02d08d80(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02d08da0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d08da8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049020c, data_104911b4, data_101df838, Token,
                            data_10485ed8, data_10486e88, data_101df828, Token, data_10485ed0,
                            data_10486d38, data_101df818);

extern "C" bool fn_02d08db4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
