#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02463564(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024635b8(void* p) { return true; }

extern "C" void fn_0383ec68(void*, int, int, void*);

extern "C" void fn_0383f67c(void*, void*);

namespace {
struct OwnerFlagContext {
    void* owner;
    char unknown_4[0x1C];
    char field_20;
};
} // namespace

extern "C" void fn_024638a4(void** object, void* context) {
    OwnerFlagContext* self = reinterpret_cast<OwnerFlagContext*>(object);
    fn_0383f67c(&self->field_20, context);
    fn_0383ec68(self->owner, 0x1C, 0, 0);
}

extern "C" unsigned char data_100bc82c[];

extern "C" unsigned char data_100bc820[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_024638e8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bc82c;
        fn_030e9aa8(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bc820;
    }
    fn_030e9aa8(self, (char*)self + 24, &key);
}

extern "C" bool fn_02463b88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02463b94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02463ba0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02463bac(void* p) { return false; }

extern "C" bool fn_02463bb4(void* p) { return false; }

extern "C" bool fn_02463bbc(void* p) { return true; }

extern "C" bool fn_02463bc4(void* p) { return false; }

extern "C" bool fn_02463bcc(void* p) { return false; }

extern "C" bool fn_02463bd4(void* p) { return true; }

extern "C" void* fn_02463be0(void*, void*) { return 0; }

extern "C" int fn_02463be8(const void*) { return 0; }

extern "C" bool fn_02463bf0(void* p) { return true; }

extern "C" void* fn_02463bf8(const void*) { return 0; }

extern "C" bool fn_02463c00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02463c14(void*) {}

extern "C" void* fn_02463c18(const void*, unsigned int) { return 0; }

extern "C" bool fn_02463c20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aff0, data_1048aff4, data_100bc7b0, Token,
                            data_10485ed4, data_10486d3c, data_100bc7a0, Token, data_10485ed0,
                            data_10486d38, data_100bc790);

extern "C" bool fn_02463c28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
