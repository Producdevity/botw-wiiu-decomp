#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0254130c(void* p) { return false; }

extern "C" bool fn_02541314(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100da618[];

extern "C" void* fn_025413f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100da618;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0254145c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025414b0(void*, void*) { return true; }

extern "C" void fn_0254169c(void*) {}

extern "C" unsigned char data_100da608[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_025416a0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100da608;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104cff0c;

extern "C" float data_104cff10;

extern "C" float data_104cff14;

extern "C" unsigned data_104cff18;

extern "C" const float data_100da610;

extern "C" const float data_100da614;

extern "C" void fn_025416e0() {
    data_104cff0c = 0;
    data_104cff10 = data_100da610;
    data_104cff14 = data_100da614;
    data_104cff18 = 0x8004efu;
}

extern "C" bool fn_02541720(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0254172c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02541738(void*) { return false; }

extern "C" bool fn_02541740(void*) { return false; }

extern "C" bool fn_02541748(void* p) { return true; }

extern "C" bool fn_02541750(void* p) { return false; }

extern "C" bool fn_02541758(void* p) { return false; }

extern "C" bool fn_02541760(void*) { return true; }

extern "C" void fn_02541768(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02541778(const void* object) {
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

extern "C" void* fn_02541780(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025417a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025417a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b7ec, data_1048b7f0, data_100da5d4, Token,
                            data_10485ed8, data_10486e88, data_100da5c4, Token, data_10485ed0,
                            data_10486d38, data_100da5b4);

extern "C" bool fn_025417b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
