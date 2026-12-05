#include "botw/virtual_child_forwarding.h"

extern "C" bool fn_02566554(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02566590(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" unsigned data_104d0e2c;

extern "C" float data_104d0e30;

extern "C" float data_104d0e34;

extern "C" unsigned data_104d0e38;

extern "C" const float data_100e1438;

extern "C" const float data_100e143c;

extern "C" void fn_02566634() {
    data_104d0e2c = 0;
    data_104d0e30 = data_100e1438;
    data_104d0e34 = data_100e143c;
    data_104d0e38 = 0x8004efu;
}
