#include "botw/virtual_child_forwarding.h"
#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02787494(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027874d0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02787644 {
    unsigned char unknown_0[40];
    RangedHandle handle_28;
};

extern "C" void fn_02787644(Opaque_02787644* self, unsigned flags) {
    if (self) {
        self->handle_28.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_027876c4(void* p) { return true; }

struct Opaque_027876cc_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_027876cc {
    void* context;
    unsigned char unknown_04[36];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_45[3];
    Opaque_027876cc_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_1012c614;

extern "C" void fn_027876cc(Opaque_027876cc* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_1012c614, 0);
}

extern "C" unsigned char data_1012c634[];

extern "C" unsigned char data_1012c644[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_027878b0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012c634;
        fn_030e9ff4(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012c644;
    }
    fn_030e9ff4(self, (char*)self + 36, &key);
}

extern "C" bool fn_027879fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02787a08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02787a14(void* p) { return false; }

extern "C" bool fn_02787a1c(void* p) { return false; }

extern "C" bool fn_02787a24(void* p) { return true; }

extern "C" bool fn_02787a2c(void* p) { return false; }

extern "C" bool fn_02787a34(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02787a4c(const void* object) {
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

extern "C" void* fn_02787a54(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02787a74(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02787a7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_02787a8c(void* object) {
    char* base = (char*)object;
    *((char*)object + 40) = 0;
    *((char*)object + 44) = 0;
    char* flag = base + 45;
    *flag = 0;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cdc8, data_1048cdcc, data_1012c5c4, Token,
                            data_10485ed8, data_10486e88, data_1012c5b4, Token, data_10485ed0,
                            data_10486d38, data_1012c5a4);

extern "C" bool fn_02787aa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
