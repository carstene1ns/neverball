
#ifndef GETTEXT_H
#define GETTEXT_H

#include <stdbool.h>

bool gettext_load(const char *lang);
void gettext_load_default();

const char *gettext(const char *msgid);

#endif // GETTEXT_H
