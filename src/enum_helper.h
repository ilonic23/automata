#ifndef ENUM_HELPER_H
#define ENUM_HELPER_H

#define AS_ENUM(name) name,
#define AS_STRING(name) #name,
#define AS_CHECK(name) if (strcmp(s, #name) == 0) return name;

#endif // ENUM_HELPER_H
