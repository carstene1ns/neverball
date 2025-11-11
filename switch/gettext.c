
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <switch.h>
#include "gettext.h"
#include "log.h"
#include "base_config.h"

#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

static struct hash { char *key; char *value; } *hash = NULL;
static bool available = false;

/* Expand some escape sequences found in the argument string. */
static char *expand_escape(const char *str) {
	char *retval, *rp;
	const char *cp = str;

	retval = (char *) malloc(strlen(str) + 1);
	if (retval == NULL) {
		printf("memory error!\n");
		return NULL;
	}
	rp = retval;

	while (cp[0] != '\0' && cp[0] != '\\')
		*rp++ = *cp++;

	if (cp[0] != '\0') {
		do {
			/* Here cp[0] == '\\'. */
			switch (*++cp) {
			case '\"': /* " */
				*rp++ = '\"';
				++cp;
				break;
			case 'a': /* alert */
				*rp++ = '\a';
				++cp;
				break;
			case 'b': /* backspace */
				*rp++ = '\b';
				++cp;
				break;
			case 'f': /* form feed */
				*rp++ = '\f';
				++cp;
				break;
			case 'n': /* new line */
				*rp++ = '\n';
				++cp;
				break;
			case 'r': /* carriage return */
				*rp++ = '\r';
				++cp;
				break;
			case 't': /* horizontal tab */
				*rp++ = '\t';
				++cp;
				break;
			case 'v': /* vertical tab */
				*rp++ = '\v';
				++cp;
				break;
			case '\\':
				*rp = '\\';
				++cp;
				break;
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7': {
					int ch = *cp++ - '0';

					if (*cp >= '0' && *cp <= '7') {
						ch *= 8;
						ch += *cp++ - '0';

						if (*cp >= '0' && *cp <= '7') {
							ch *= 8;
							ch += *cp++ - '0';
						}
					}
					*rp = ch;
				}
				break;
			default:
				*rp = '\\';
				break;
			}

			while (cp[0] != '\0' && cp[0] != '\\')
				*rp++ = *cp++;

		} while (cp[0] != '\0');
	}

	/* Terminate string */
	*rp = '\0';

	return retval;
}

bool gettext_load(const char *lang) {
	char filename[30];	

	/* load from romfs */
	snprintf(filename, sizeof(filename), "%s%s.po", CONFIG_LOCALE, lang);
	FILE *fptr = fopen(filename, "r");
	if(!fptr) {
		log_printf("error loading %s\n", filename);
		available = false;
		return available;
	}

	/* clear old if needed */
	if(hash) {
		log_printf("clearing %d entries\n", shlen(hash));
		for(int i = 0; i < shlen(hash); i++) {
			free(hash[i].value); /* expand_escape() duplicated the string */
		}

		shfree(hash);
	}

	sh_new_arena(hash);

	char line[200];
	char *saved_id = NULL;
	while (fgets(line, sizeof(line), fptr)) {
		/* lines starting with # are comments */
		if (line[0] == '#')
			continue;

		if (strncmp(line, "msgid \"", 7) == 0) {
			if (saved_id) {
				printf("broken msgstr!\n");
				free(saved_id);
				saved_id = NULL;
			}
			char *msgid = &line[7];
			char *end = strrchr(msgid, '"');
			if (end && end - msgid > 1) {
				*end = 0;
				saved_id = strdup(msgid);
			}
		} else if (strncmp(line, "msgstr \"", 8) == 0) {
			if (!saved_id)
				continue;

			char *msgstr = &line[8];
			char *end = strrchr(msgstr, '"');
			if (end && end - msgstr > 1) {
				*end = 0;
				shput(hash, saved_id, expand_escape(msgstr));
			}
			free(saved_id);
			saved_id = NULL;
		}
	}
	fclose(fptr);

	log_printf("loaded %s.po\n", lang);
	available = true;
	return available;
}

void gettext_load_default() {
	SetLanguage Language = SetLanguage_ENUS;
	u64 LanguageCode = 0;
	bool has_lang = false;

	/* Get system language */
	Result rc = setInitialize();
	if (R_SUCCEEDED(rc)) {
		rc = setGetSystemLanguage(&LanguageCode);
		if (R_SUCCEEDED(rc))
			rc = setMakeLanguage(LanguageCode, &Language);

		if (R_SUCCEEDED(rc))
			has_lang = true;

		setExit();
	}

	if(!has_lang) return;

	switch(Language) {
		case SetLanguage_JA:
		case SetLanguage_FR:
		case SetLanguage_DE:
		case SetLanguage_IT:
		case SetLanguage_ES:
		case SetLanguage_KO:
		case SetLanguage_NL:
		case SetLanguage_RU:
			gettext_load((char*)&LanguageCode); /* two character code */
			break;

		case SetLanguage_ENGB:
			gettext_load("en_GB");
			break;

		case SetLanguage_FRCA:
			gettext_load("fr"); /* probably ok */
			break;

		case SetLanguage_ES419:
			gettext_load("es"); /* probably ok */
			break;

		case SetLanguage_PT:
			gettext_load("pt_PT");
			break;

		case SetLanguage_PTBR:
			gettext_load("pt_BR");
			break;

		case SetLanguage_ZHCN:
			gettext_load("zh_CN");
			break;

		case SetLanguage_ZHTW:
			gettext_load("zh_TW");
			break;

		case SetLanguage_ZHHANS:
		case SetLanguage_ZHHANT:
		case SetLanguage_ENUS:
		default:
			log_printf("language: using default english.");
			break;
	}
}

const char *gettext(const char *msgid) {
	if(available) {
		int i = shgeti(hash, msgid);
		if (i != -1) {
			return hash[i].value;
		}
	}

	/* fallback to untranslated string */
	return msgid;
}
