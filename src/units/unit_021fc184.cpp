#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021fa590(void*, const void*);

extern "C" unsigned char data_1005059c[];

extern "C" void* fn_021fbff4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_021fa590(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005059c;
    return storage;
}

extern "C" void fn_021fa658(void* object, unsigned flags);

extern "C" void fn_021fc058(void* object, unsigned flags) {
    teardown::destroy<fn_021fa658, 0, 0>(object, flags);
}

namespace {
struct Item {
    char padding_0[0x34];
    char member[1];
};
} // namespace

extern "C" void* fn_02c19904(void*, int);

extern "C" int fn_02c19940(void*);

extern "C" int fn_02c1998c(void*);

extern "C" int fn_03396390(void*);

extern "C" int fn_021fc0c0(void** owner_slot) {
    int index;
    int count;
    Item* item;
    if (fn_02c19940(*owner_slot) != 0) {
        count = fn_02c1998c(*owner_slot);
        index = 0;
        if (count > 0) {
            do {
                item = (Item*)fn_02c19904(*owner_slot, index);
                int found = (item != 0) && (fn_03396390(item->member) != 0);
                if (found) {
                    return 1;
                }
                count -= 1;
                index += 1;
            } while (count != 0);
        }
    }
    return 0;
}

extern "C" bool fn_021fc1d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fc1e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fc1f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fc1fc(void*) { return false; }

extern "C" bool fn_021fc204(void*) { return false; }

extern "C" bool fn_021fc20c(void* p) { return true; }

extern "C" bool fn_021fc214(void* p) { return false; }

extern "C" bool fn_021fc21c(void* p) { return false; }

extern "C" bool fn_021fc224(void*) { return true; }

extern "C" void fn_021fc22c(void*) {}

extern "C" void* fn_021fc230(void*, void*) { return 0; }

extern "C" int fn_021fc238(const void*) { return 0; }

extern "C" bool fn_021fc240(void*, void*, void*) { return true; }

extern "C" void* fn_021fc248(const void*) { return 0; }

extern "C" bool fn_021fc250(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fc264(void*) {}

extern "C" void* fn_021fc268(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fc270(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a08, data_10488a0c, data_10050584, Pointer,
                            data_104889f0, data_104889f4, data_10050574, Pointer, data_10485ed4,
                            data_10486d3c, data_10050564, Pointer, data_10485ed0, data_10486d38,
                            data_10050554);

extern "C" bool fn_021fc278(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
