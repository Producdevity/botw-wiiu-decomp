#include "botw/virtual_child_forwarding.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02557a84(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02557ac0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x30));
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02557bbc(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02557c18(void* p) { return true; }

extern "C" unsigned char data_100de09c[];

extern "C" unsigned char data_100de094[];

extern "C" unsigned char data_100de0b0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02558070(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100de094;
            key.string = (const char*)data_100de09c;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100de0b0;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_02558250(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0255825c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02558268(void* p) { return false; }

extern "C" bool fn_02558270(void* p) { return false; }

extern "C" bool fn_02558278(void* p) { return true; }

extern "C" bool fn_02558280(void* p) { return false; }

extern "C" bool fn_02558288(void* p) { return false; }

extern "C" bool fn_02558290(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025582a8(const void* object) {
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

extern "C" void* fn_025582b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025582d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025582d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8f0, data_1048b8f4, data_100de038, Token,
                            data_10485ed8, data_10486e88, data_100de028, Token, data_10485ed0,
                            data_10486d38, data_100de018);

extern "C" bool fn_025582e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
