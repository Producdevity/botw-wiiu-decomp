#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02872f28(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02872f64(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02873034(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02873088(void* p) { return true; }

extern "C" unsigned char data_1014ac54[];

extern "C" unsigned char data_1014ac60[];

extern "C" unsigned char data_1014ac4c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_0287351c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1014ac60;
            key.string = (const char*)data_1014ac54;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014ac4c;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_104ea980;

extern "C" float data_104ea984;

extern "C" float data_104ea988;

extern "C" unsigned data_104ea98c;

extern "C" const float data_1014ac70;

extern "C" const float data_1014ac74;

extern "C" void fn_028735b0() {
    data_104ea980 = 0;
    data_104ea984 = data_1014ac70;
    data_104ea988 = data_1014ac74;
    data_104ea98c = 0x8004efu;
}

extern "C" bool fn_028735f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028735fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02873608(void* p) { return false; }

extern "C" bool fn_02873610(void* p) { return false; }

extern "C" bool fn_02873618(void* p) { return true; }

extern "C" bool fn_02873620(void* p) { return false; }

extern "C" bool fn_02873628(void* p) { return false; }

extern "C" bool fn_02873630(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02873648(const void* object) {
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

extern "C" void* fn_02873650(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02873670(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02873678(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d7c0, data_1048d7c4, data_1014ac18, Token,
                            data_10485ed8, data_10486e88, data_1014ac08, Token, data_10485ed0,
                            data_10486d38, data_1014abf8);

extern "C" bool fn_02873684(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
