#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027674a4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1012835c[];

extern "C" void* fn_027674e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1012835c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0276754c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027675a0(void*, void*) { return true; }

extern "C" void fn_027675d4(void*) {}

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" unsigned char data_10128348[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027675d8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10128348;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e34ec;

extern "C" float data_104e34f0;

extern "C" float data_104e34f4;

extern "C" unsigned data_104e34f8;

extern "C" const float data_10128354;

extern "C" const float data_10128358;

extern "C" void fn_02767618() {
    data_104e34ec = 0;
    data_104e34f0 = data_10128354;
    data_104e34f4 = data_10128358;
    data_104e34f8 = 0x8004efu;
}

extern "C" bool fn_02767658(void*) { return false; }

extern "C" bool fn_02767660(void*) { return false; }

extern "C" bool fn_02767668(void* p) { return true; }

extern "C" bool fn_02767670(void* p) { return false; }

extern "C" bool fn_02767678(void* p) { return false; }

extern "C" bool fn_02767680(void*) { return true; }

extern "C" void fn_02767688(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02767698(const void* object) {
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

extern "C" void* fn_027676a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027676c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027676c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cc70, data_1048cc74, data_10128328, Token,
                            data_10485ed8, data_10486e88, data_10128318, Token, data_10485ed0,
                            data_10486d38, data_10128308);

extern "C" bool fn_027676d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
