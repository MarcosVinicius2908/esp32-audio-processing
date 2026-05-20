#ifndef NOTE_DETECTION_H
#define NOTE_DETECTION_H

#include <stdbool.h>

extern float g_cents_error;

extern char g_is_tuned[16];

extern char g_note_name[16];

void detect_note(float freq);

#endif