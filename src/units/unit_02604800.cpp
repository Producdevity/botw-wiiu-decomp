#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026044a8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026044e4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f4d48[];

extern "C" void* fn_02604520(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f4d48;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260458c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026045e0(void*, void*) { return true; }

extern "C" int fn_0294fcec(int, int);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_100f4d14;

extern "C" int data_100f4d1c;

namespace {
struct Owner {
    int id;
    unsigned char unknown_4[0x1C];
    int* otherId;
};
inline int matchesId(int a, int b) { return fn_0294fcec(a, b); }
} // namespace

extern "C" void fn_026045e8(void* object, void* output) {
    int* table = &data_100f4d1c;
    if (matchesId(((Owner*)object)->id, *((Owner*)object)->otherId) != 0) {
        table = &data_100f4d14;
    }
    fn_037b8284(object, table, output);
}

extern "C" void fn_026047bc(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_100f4d34[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026047c0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f4d34;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_02604854(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02604860(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0260486c(void*) { return false; }

extern "C" bool fn_02604874(void*) { return false; }

extern "C" bool fn_0260487c(void* p) { return true; }

extern "C" bool fn_02604884(void* p) { return false; }

extern "C" bool fn_0260488c(void* p) { return false; }

extern "C" bool fn_02604894(void*) { return true; }

extern "C" void fn_0260489c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026048ac(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026048b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026048d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026048dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048beec, data_1048bef0, data_100f4d04, Token,
                            data_10485ed8, data_10486e88, data_100f4cf4, Token, data_10485ed0,
                            data_10486d38, data_100f4ce4);

extern "C" bool fn_026048e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
