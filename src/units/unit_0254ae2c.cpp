#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0254a8e0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0254a91c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0254a958(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0254a220(void*, const void*);

extern "C" unsigned char data_100dc290[];

extern "C" void* fn_0254a994(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0254a220(storage, a);
    *(const void**)((char*)storage + 12) = data_100dc290;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_0254a2ac(void* object, unsigned flags);

extern "C" void fn_0254aa00(void* object, unsigned flags) {
    teardown::destroy<fn_0254a2ac, 0, 0>(object, flags);
}

extern "C" unsigned data_104d02a0;

extern "C" float data_104d02a4;

extern "C" float data_104d02a8;

extern "C" unsigned data_104d02ac;

extern "C" const float data_100dc288;

extern "C" const float data_100dc28c;

extern "C" void fn_0254ae2c() {
    data_104d02a0 = 0;
    data_104d02a4 = data_100dc288;
    data_104d02a8 = data_100dc28c;
    data_104d02ac = 0x8004efu;
}

extern "C" bool fn_0254ae6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0254aeb0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0254af18(void*) { return false; }

extern "C" bool fn_0254af20(void*) { return false; }

extern "C" bool fn_0254af28(void* p) { return true; }

extern "C" bool fn_0254af30(void*, void*) { return true; }

extern "C" void fn_0254af38(void*) {}

extern "C" bool fn_0254af3c(void* p) { return false; }

extern "C" bool fn_0254af44(void* p) { return false; }

extern "C" bool fn_0254af4c(void*) { return true; }

extern "C" void fn_0254af54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0254b240(const void* object) {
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

extern "C" void* fn_0254b248(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254b268(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0254b270(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0254b27c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0254b2b8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0254b2f4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b88c, data_1048b888, data_100dc254, Pointer,
                            data_1048b880, data_1048b884, data_100dc244, Pointer, data_10485ed8,
                            data_10486e88, data_100dc234, Pointer, data_10485ed0, data_10486d38,
                            data_100dc224);

extern "C" bool fn_0254b330(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
