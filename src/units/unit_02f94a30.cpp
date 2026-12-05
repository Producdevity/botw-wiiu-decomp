#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_02f93838(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0xffffffffu;
        context[0] = 0xffffffffu;
    }
    return context;
}

typedef int s32;

namespace {
struct Registry {
    unsigned char padding_0[0x1B94];
    int slot;
};
} // namespace

extern "C" int fn_02f9399c(void*);

extern "C" int fn_03089a30(void);

extern "C" s32 fn_02f93a0c(void* object, void* key) {
    int slot;
    if ((fn_03089a30() != 0 && key != (void*)0xE) || ((Registry*)object)->slot != -1 ||
        (slot = fn_02f9399c(key), slot == -1)) {
        return 0;
    }
    ((Registry*)object)->slot = slot;
    return 1;
}

extern "C" void fn_02f93a94(void* p, unsigned v) { *(unsigned*)((char*)p + 7064) = v; }

namespace {}

extern "C" bool fn_02f93fe0(int value) { return value == 12 || value == 19; }

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_105403b4;

extern "C" int fn_02f94560() {
    ((Action)data_105403b4.vtable[7])(&data_105403b4);
    return data_105403b4.value;
}

extern "C" unsigned int fn_02f95684(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f9568c(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::KeyRecord KeyRecord;
    const bounded_record_lookup::RecordArray<KeyRecord>& array = tables->keys;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(KeyRecord);
        records += offset;
    }
    return reinterpret_cast<const KeyRecord*>(records)->key;
}

extern "C" const void* fn_02f956dc(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::ValueRecord ValueRecord;
    const bounded_record_lookup::RecordArray<ValueRecord>& array = tables->values;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(ValueRecord);
        records += offset;
    }
    return reinterpret_cast<const ValueRecord*>(records)->value;
}

extern "C" const float data_10238880;

extern "C" float fn_02f956fc(void* p) { return data_10238880; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492084, data_10492088, data_102387a4, Pointer,
                            data_10486708, data_10486fec, data_10238794, Pointer, data_10486700,
                            data_10486f80, data_10238784, Token, data_104866fc, data_10486f7c,
                            data_10238774, Token, data_104866f8, data_10486f78, data_10238734);

extern "C" bool fn_02f95e18(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
