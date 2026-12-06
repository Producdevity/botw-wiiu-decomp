#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02341598(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023415ec(void* p) { return true; }

typedef int s32;

extern "C" void fn_0344a898(void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct OwnerValueSource {
    void* owner;
    unsigned char unknown_4[0x1C];
    s32 value;
};
} // namespace

extern "C" void fn_0234174c(void* object_ptr) {
    OwnerValueSource* object = static_cast<OwnerValueSource*>(object_ptr);
    void* target = fn_037966a8(object->owner);
    if (target != 0) {
        s32 value = object->value;
        fn_0344a898(target, &value);
    }
}

extern "C" unsigned char data_10089b10[];

extern "C" unsigned char data_10089b20[];

extern "C" unsigned char data_10089b08[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02341794(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10089b20;
            key.string = (const char*)data_10089b10;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10089b08;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_0234187c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02341888(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02341894(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023418a0(void* p) { return false; }

extern "C" bool fn_023418a8(void* p) { return false; }

extern "C" bool fn_023418b0(void* p) { return true; }

extern "C" bool fn_023418b8(void* p) { return false; }

extern "C" bool fn_023418c0(void* p) { return false; }

extern "C" bool fn_023418c8(void* p) { return true; }

extern "C" void* fn_023418d4(void*, void*) { return 0; }

extern "C" int fn_023418dc(const void*) { return 0; }

extern "C" bool fn_023418e4(void* p) { return true; }

extern "C" void* fn_023418ec(const void*) { return 0; }

extern "C" bool fn_023418f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02341908(void*) {}

extern "C" void* fn_0234190c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02341914(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489f4c, data_10489f50, data_10089af4, Token,
                            data_10485ed4, data_10486d3c, data_10089ae4, Token, data_10485ed0,
                            data_10486d38, data_10089ad4);

extern "C" bool fn_0234191c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
