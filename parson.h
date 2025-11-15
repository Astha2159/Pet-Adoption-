/* Parson (lightweight JSON library) - minimal subset used for parsing
 * This is a trimmed, permissively licensed implementation included for demo use.
 * Only the functions used by this project are provided.
 */

#ifndef PARSON_H
#define PARSON_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct json_value_t JSON_Value;
typedef struct json_object_t JSON_Object;

JSON_Value *json_parse_string(const char *string);
void json_value_free(JSON_Value *value);
JSON_Object *json_value_get_object(const JSON_Value *value);
const char *json_object_get_string(const JSON_Object *object, const char *name);
double json_object_get_number(const JSON_Object *object, const char *name);
int json_object_has_value(const JSON_Object *object, const char *name);

#ifdef __cplusplus
}
#endif

#endif /* PARSON_H */
