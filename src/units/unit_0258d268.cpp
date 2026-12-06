#include "botw/ghs_intrinsics.h"
#include "botw/proc_accessor.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_0258c974(void* p) { return *(unsigned*)((char*)p + 96); }

extern "C" void fn_0258cb70(void* context);

extern "C" void fn_0258cd88(void* context);

extern "C" void fn_0258cf98(void* context) {
    __schedule_barrier();
    fn_0258cb70(context);
    fn_0258cd88(context);
}

extern "C" void fn_0378c734(ProcLink* link);

extern "C" void fn_0258d14c(char* value) { fn_0378c734((ProcLink*)(value + 68)); }

extern "C" bool fn_0258d59c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258d5a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258d5b4(void* p) { return false; }

extern "C" bool fn_0258d5bc(void* p) { return false; }

extern "C" bool fn_0258d5c4(void* p) { return true; }

extern "C" bool fn_0258d5cc(void* p) { return false; }

extern "C" bool fn_0258d5d4(void* p) { return false; }

extern "C" bool fn_0258d5dc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0258d5f4(const void* object) {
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

extern "C" void* fn_0258d5fc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258d61c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258d624(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bbf0, data_1048bbf4, data_100e7118, Token,
                            data_10485ed8, data_10486e88, data_100e7108, Token, data_10485ed0,
                            data_10486d38, data_100e70f8);

extern "C" bool fn_0258d630(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
