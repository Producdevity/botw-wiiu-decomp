#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0292d494(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0292d4d0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027e09cc(void*, const void*);

extern "C" unsigned char data_10168a80[];

extern "C" void* fn_0292d570(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_027e09cc(storage, a);
    *(const void**)((char*)storage + 12) = data_10168a80;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_027e0a60(void* object, unsigned flags);

extern "C" void fn_0292d5dc(void* object, unsigned flags) {
    teardown::destroy<fn_027e0a60, 0, 0>(object, flags);
}

extern "C" unsigned data_104f20b8;

extern "C" float data_104f20bc;

extern "C" float data_104f20c0;

extern "C" unsigned data_104f20c4;

extern "C" const float data_10168a78;

extern "C" const float data_10168a7c;

extern "C" void fn_0292d7ac() {
    data_104f20b8 = 0;
    data_104f20bc = data_10168a78;
    data_104f20c0 = data_10168a7c;
    data_104f20c4 = 0x8004efu;
}

extern "C" bool fn_0292d7ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0292d830(void*) { return false; }

extern "C" bool fn_0292d838(void*) { return false; }

extern "C" bool fn_0292d840(void* p) { return true; }

extern "C" bool fn_0292d848(void* p) { return false; }

extern "C" bool fn_0292d850(void* p) { return false; }

extern "C" bool fn_0292d858(void*) { return true; }

extern "C" void fn_0292d860(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0292da00(const void* object) {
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

extern "C" void* fn_0292da08(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0292da28(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292da30(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0292da3c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0292da78(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048df64, data_1048df68, data_10168a5c, Pointer,
                            data_1048cf68, data_1048cf64, data_10168a4c, Pointer, data_1048cf60,
                            data_1048cf5c, data_10168a3c, Token, data_10485ed8, data_10486e88,
                            data_10168a2c, Token, data_10485ed0, data_10486d38, data_10168a1c);

extern "C" bool fn_0292dab4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
