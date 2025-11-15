#include "parson.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Very small JSON parser to extract top-level object string/number values.
   Not a full-featured parser — sufficient for this demo project's needs.
*/

struct json_value_t { JSON_Object *obj; };
struct json_object_t { char *text; };

static char *strdup_safe(const char *s) { if (!s) return NULL; size_t n = strlen(s)+1; char *p = (char*)malloc(n); if (p) memcpy(p,s,n); return p; }

JSON_Value *json_parse_string(const char *string) {
    if (!string) return NULL;
    JSON_Value *v = (JSON_Value*)malloc(sizeof(JSON_Value));
    JSON_Object *o = (JSON_Object*)malloc(sizeof(JSON_Object));
    o->text = strdup_safe(string);
    v->obj = o;
    return v;
}

void json_value_free(JSON_Value *value) {
    if (!value) return;
    if (value->obj) {
        if (value->obj->text) free(value->obj->text);
        free(value->obj);
    }
    free(value);
}

JSON_Object *json_value_get_object(const JSON_Value *value) {
    if (!value) return NULL;
    return value->obj;
}

static const char *find_key(const char *s, const char *key) {
    if (!s || !key) return NULL;
    const char *p = s;
    size_t keylen = strlen(key);
    while ((p = strstr(p, "\"")) != NULL) {
        p++; // after quote
        if (strncmp(p, key, keylen) == 0 && p[keylen] == '"') {
            // ensure it's a full key
            const char *colon = strchr(p + keylen + 1, ':');
            if (colon) return colon + 1;
        }
        p++;
    }
    return NULL;
}

int json_object_has_value(const JSON_Object *object, const char *name) {
    if (!object || !object->text) return 0;
    const char *p = find_key(object->text, name);
    return p != NULL;
}

const char *json_object_get_string(const JSON_Object *object, const char *name) {
    if (!object || !object->text) return NULL;
    const char *p = find_key(object->text, name);
    if (!p) return NULL;
    // skip whitespace
    while (*p && isspace((unsigned char)*p)) p++;
    if (*p == '"') {
        p++;
        const char *start = p;
        while (*p && *p != '"') p++;
        size_t len = p - start;
        char *out = (char*)malloc(len + 1);
        if (!out) return NULL;
        memcpy(out, start, len);
        out[len] = '\0';
        return out; // caller must free
    }
    // not a string
    return NULL;
}

double json_object_get_number(const JSON_Object *object, const char *name) {
    if (!object || !object->text) return 0.0;
    const char *p = find_key(object->text, name);
    if (!p) return 0.0;
    // skip whitespace
    while (*p && isspace((unsigned char)*p)) p++;
    // parse number
    char tmp[64] = {0};
    int i = 0;
    while (*p && (isdigit((unsigned char)*p) || *p=='-' || *p=='+' || *p=='.' || *p=='e' || *p=='E') && i < (int)sizeof(tmp)-1) {
        tmp[i++] = *p++;
    }
    tmp[i] = '\0';
    if (i==0) return 0.0;
    return atof(tmp);
}

// Note: json_object_get_string allocates memory for the result. Caller should free it.

