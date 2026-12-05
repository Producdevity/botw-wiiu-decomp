#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"

extern "C" bool fn_024c1c60(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024c1c9c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_024c1cd8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024c1d14(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104cb674;

extern "C" float data_104cb678;

extern "C" float data_104cb67c;

extern "C" unsigned data_104cb680;

extern "C" const float data_100c7710;

extern "C" const float data_100c7714;

extern "C" void fn_024c1d68() {
    data_104cb674 = 0;
    data_104cb678 = data_100c7710;
    data_104cb67c = data_100c7714;
    data_104cb680 = 0x8004efu;
}
