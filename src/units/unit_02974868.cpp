#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0297406c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_029740a8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_029740e4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02974120(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10171f9c[];

extern "C" const float data_10171f18;

extern "C" void* fn_02974174(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10171f9c;
    {
        char* m1 = (char*)storage + 32;
        if (!m1)
            m1 = (char*)fn_0308e578(20);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 52;
        if (!m2)
            m2 = (char*)fn_0308e578(1);
        if (m2) {
            *(unsigned char*)(m2) = 0;
        }
    }
    *(float*)((char*)storage + 56) = data_10171f18;
    return storage;
}

extern "C" void fn_02974230(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02974284(void* p) { return true; }

extern "C" void fn_02974784(void* object) {
    unsigned int flags = *(unsigned char*)((char*)object + 52);
    flags &= ~1;
    *(unsigned char*)((char*)object + 52) = flags;
}

extern "C" unsigned data_104f4258;

extern "C" float data_104f425c;

extern "C" float data_104f4260;

extern "C" unsigned data_104f4264;

extern "C" const float data_10171f94;

extern "C" const float data_10171f98;

extern "C" void fn_02974868() {
    data_104f4258 = 0;
    data_104f425c = data_10171f94;
    data_104f4260 = data_10171f98;
    data_104f4264 = 0x8004efu;
}

extern "C" bool fn_029748a8(void* p) { return false; }

extern "C" bool fn_029748b0(void* p) { return false; }

extern "C" bool fn_029748b8(void* p) { return true; }

extern "C" bool fn_029748c0(void* p) { return false; }

extern "C" bool fn_029748c8(void* p) { return false; }

extern "C" bool fn_029748d0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029748e8(const void* object) {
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

extern "C" void* fn_029748f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02974910(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02974918(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e28c, data_1048e290, data_10171f08, Token,
                            data_10485ed8, data_10486e88, data_10171ef8, Token, data_10485ed0,
                            data_10486d38, data_10171ee8);

extern "C" bool fn_02974924(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
