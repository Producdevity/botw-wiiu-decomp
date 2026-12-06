#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025bb3d0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025bb550(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025bb5a4(void*, void*) { return true; }

extern "C" unsigned char data_100ecbc0[];

extern "C" unsigned char data_100ecb9c[];

extern "C" unsigned char data_100ecbac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_025bbdec(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100ecb9c;
            key.string = (const char*)data_100ecbc0;
            key_ref = &key;
            fn_030ea0cc(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea164(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ecbac;
    }
    last_ref = key_ref;
    fn_030ea23c(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_025bc0a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025bc0b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025bc0c0(void*) { return false; }

extern "C" bool fn_025bc0c8(void*) { return false; }

extern "C" bool fn_025bc0d0(void* p) { return true; }

extern "C" bool fn_025bc0d8(void* p) { return false; }

extern "C" bool fn_025bc0e0(void* p) { return false; }

extern "C" bool fn_025bc0e8(void*) { return true; }

extern "C" void fn_025bc0f0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025bc100(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_025bc108(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025bc128(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025bc130(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd50, data_1048bd4c, data_100ecb00, Token,
                            data_10485ed8, data_10486e88, data_100ecaf0, Token, data_10485ed0,
                            data_10486d38, data_100ecae0);

extern "C" bool fn_025bc13c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
