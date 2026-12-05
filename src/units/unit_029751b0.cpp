#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02974eb0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1017227c[];

extern "C" void* fn_02974f50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1017227c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02974fbc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02975010(void*, void*) { return true; }

extern "C" void fn_02975044(void*) {}

extern "C" unsigned data_104f4278;

extern "C" float data_104f427c;

extern "C" float data_104f4280;

extern "C" unsigned data_104f4284;

extern "C" const float data_10172274;

extern "C" const float data_10172278;

extern "C" void fn_029751b0() {
    data_104f4278 = 0;
    data_104f427c = data_10172274;
    data_104f4280 = data_10172278;
    data_104f4284 = 0x8004efu;
}

extern "C" bool fn_029751f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02975234(void*) { return false; }

extern "C" bool fn_0297523c(void*) { return false; }

extern "C" bool fn_02975244(void* p) { return true; }

extern "C" bool fn_0297524c(void* p) { return false; }

extern "C" bool fn_02975254(void* p) { return false; }

extern "C" bool fn_0297525c(void*) { return true; }

extern "C" void fn_02975264(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02975404(const void* object) {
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

extern "C" void* fn_0297540c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0297542c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02975434(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e29c, data_1048e2a0, data_1017223c, Token,
                            data_10485ed8, data_10486e88, data_1017222c, Token, data_10485ed0,
                            data_10486d38, data_1017221c);

extern "C" bool fn_02975440(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
