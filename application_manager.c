#include "application_manager.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

static int application_id_counter = 1;

int application_submit(ApplicationList *list, int user_id, int pet_id, const char *user_name,
                       const char *user_email, const char *user_phone, const char *user_address,
                       const char *residence_type, int pet_ownership, const char *pet_care_plan) {
    if (list == NULL || user_name == NULL || user_email == NULL || pet_care_plan == NULL) {
        return -1;
    }
    
    AdoptionApplication new_app;
    new_app.application_id = application_id_counter++;
    new_app.user_id = user_id;
    new_app.pet_id = pet_id;
    
    strncpy(new_app.user_name, user_name, MAX_NAME - 1);
    new_app.user_name[MAX_NAME - 1] = '\0';
    
    strncpy(new_app.user_email, user_email, MAX_EMAIL - 1);
    new_app.user_email[MAX_EMAIL - 1] = '\0';
    
    strncpy(new_app.user_phone, user_phone, MAX_PHONE - 1);
    new_app.user_phone[MAX_PHONE - 1] = '\0';
    
    strncpy(new_app.user_address, user_address, MAX_ADDRESS - 1);
    new_app.user_address[MAX_ADDRESS - 1] = '\0';
    
    strncpy(new_app.residence_type, residence_type, 49);
    new_app.residence_type[49] = '\0';
    
    new_app.pet_ownership = pet_ownership;
    
    strncpy(new_app.pet_care_plan, pet_care_plan, 499);
    new_app.pet_care_plan[499] = '\0';
    
    new_app.status = APP_STATUS_PENDING;
    new_app.submitted_at = time(NULL);
    new_app.updated_at = time(NULL);
    memset(new_app.status_notes, 0, sizeof(new_app.status_notes));
    
    app_list_add(list, new_app);
    return new_app.application_id;
}

AdoptionApplication* application_get_by_id(ApplicationList *list, int app_id) {
    return app_list_find_by_id(list, app_id);
}

AdoptionApplication** application_get_by_user(ApplicationList *list, int user_id, int *count) {
    if (list == NULL || count == NULL) return NULL;
    
    AdoptionApplication **results = (AdoptionApplication **)malloc(sizeof(AdoptionApplication *) * list->count);
    if (results == NULL) return NULL;
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].user_id == user_id) {
            results[*count] = &list->items[i];
            (*count)++;
        }
    }
    
    return results;
}

AdoptionApplication** application_get_by_pet(ApplicationList *list, int pet_id, int *count) {
    if (list == NULL || count == NULL) return NULL;
    
    AdoptionApplication **results = (AdoptionApplication **)malloc(sizeof(AdoptionApplication *) * list->count);
    if (results == NULL) return NULL;
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].pet_id == pet_id) {
            results[*count] = &list->items[i];
            (*count)++;
        }
    }
    
    return results;
}

AdoptionApplication** application_get_by_status(ApplicationList *list, int status, int *count) {
    if (list == NULL || count == NULL) return NULL;
    
    AdoptionApplication **results = (AdoptionApplication **)malloc(sizeof(AdoptionApplication *) * list->count);
    if (results == NULL) return NULL;
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].status == status) {
            results[*count] = &list->items[i];
            (*count)++;
        }
    }
    
    return results;
}

int application_update_status(ApplicationList *list, int app_id, int new_status, const char *notes) {
    if (list == NULL) return -1;
    
    AdoptionApplication *app = app_list_find_by_id(list, app_id);
    if (app == NULL) return -1;
    
    app->status = new_status;
    app->updated_at = time(NULL);
    
    if (notes != NULL) {
        strncpy(app->status_notes, notes, 299);
        app->status_notes[299] = '\0';
    }
    
    return 0;
}

int application_delete(ApplicationList *list, int app_id) {
    if (list == NULL) return -1;
    
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].application_id == app_id) {
            // Shift remaining items
            for (int j = i; j < list->count - 1; j++) {
                list->items[j] = list->items[j + 1];
            }
            list->count--;
            return 0;
        }
    }
    
    return -1; // Application not found
}

int application_load_from_file(ApplicationList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(APPLICATION_DATA_FILE, "rb");
    if (file == NULL) {
        return -1; // File doesn't exist
    }
    
    AdoptionApplication app;
    int count = 0;
    
    while (fread(&app, sizeof(AdoptionApplication), 1, file) == 1) {
        app_list_add(list, app);
        if (app.application_id >= application_id_counter) {
            application_id_counter = app.application_id + 1;
        }
        count++;
    }
    
    fclose(file);
    return count;
}

int application_save_to_file(ApplicationList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(APPLICATION_DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: Cannot create application data file\n");
        return -1;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (fwrite(&list->items[i], sizeof(AdoptionApplication), 1, file) != 1) {
            fclose(file);
            return -1;
        }
    }
    
    fclose(file);
    return list->count;
}

int application_get_count_by_status(ApplicationList *list, int status) {
    if (list == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].status == status) {
            count++;
        }
    }
    return count;
}

int application_get_pending_count(ApplicationList *list) {
    return application_get_count_by_status(list, APP_STATUS_PENDING);
}

int application_get_approved_count(ApplicationList *list) {
    return application_get_count_by_status(list, APP_STATUS_APPROVED);
}
