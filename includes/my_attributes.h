// my_attributes.h

#ifndef MY_ATTRIBUTES_H
#define MY_ATTRIBUTES_H

// Warns if the return value is ignored.
#if defined(__GNUC__) || defined(__clang__)
#define MY_NODISCARD __attribute__((warn_unused_result))
#else
#define MY_NODISCARD
#endif

#endif