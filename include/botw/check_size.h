#ifndef BOTW_CHECK_SIZE_H
#define BOTW_CHECK_SIZE_H

// GHS 5.3.22 compiles C++03 and has no static_assert.
#define BOTW_CHECK_SIZE(Type, size) typedef char Type##SizeCheck[sizeof(Type) == (size) ? 1 : -1]

#endif
