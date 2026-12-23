/* Design: docs/design/code-structure.md */
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/** Print one log line with the time of the simulated clock. */
void sim_log(char level, const char *tag, const char *format, ...) __attribute__((format(gnu_printf, 3, 4)));
#ifdef __cplusplus
}
#endif
