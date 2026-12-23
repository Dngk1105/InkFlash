/* Design: docs/design/code-structure.md */
#pragma once
/* Forced into ink_storage.cpp: "/littlefs/x" becomes a file in the state folder, and time is the simulated clock. */
#include <cstdio>
#include <ctime>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
const char *sim_path(const char *path) noexcept;
long long   sim_unix_time() noexcept;
int         sim_settimeofday(const timeval *now) noexcept;

namespace std {
inline FILE *sim_fopen(const char *path, const char *mode) noexcept {
    return ::fopen(sim_path(path), mode);
}

inline int sim_remove(const char *path) noexcept {
    return ::remove(sim_path(path));
}

/* Windows does not rename over an existing file. */
int sim_rename(const char *from, const char *to) noexcept;

inline time_t sim_time(time_t *) noexcept {
    return static_cast<time_t>(sim_unix_time());
}
} // namespace std

inline int sim_stat(const char *path, struct stat *out) noexcept {
    return ::stat(sim_path(path), out);
}

inline int sim_fsync(int) noexcept {
    return 0;
}

#define fopen(...)              sim_fopen(__VA_ARGS__)
#define remove(...)             sim_remove(__VA_ARGS__)
#define rename(...)             sim_rename(__VA_ARGS__)
#define time(...)               sim_time(__VA_ARGS__)
#define stat(...)               sim_stat(__VA_ARGS__)
#define fsync(...)              sim_fsync(__VA_ARGS__)
#define settimeofday(now, zone) sim_settimeofday(now)
