#ifndef APPLICATION_MANAGER_H
#define APPLICATION_MANAGER_H

#include "data_structures.h"

// Application file storage
#define APPLICATION_DATA_FILE "data/applications.dat"

// Status codes
#define APP_STATUS_PENDING 0
#define APP_STATUS_APPROVED 1
#define APP_STATUS_REJECTED 2
#define APP_STATUS_COMPLETED 3

// Function declarations
int application_submit(ApplicationList *list, int user_id, int pet_id, const char *user_name,
                       const char *user_email, const char *user_phone, const char *user_address,
                       const char *residence_type, int pet_ownership, const char *pet_care_plan);

AdoptionApplication* application_get_by_id(ApplicationList *list, int app_id);
AdoptionApplication** application_get_by_user(ApplicationList *list, int user_id, int *count);
AdoptionApplication** application_get_by_pet(ApplicationList *list, int pet_id, int *count);
AdoptionApplication** application_get_by_status(ApplicationList *list, int status, int *count);

int application_update_status(ApplicationList *list, int app_id, int new_status, const char *notes);
int application_delete(ApplicationList *list, int app_id);

// File I/O operations
int application_load_from_file(ApplicationList *list);
int application_save_to_file(ApplicationList *list);

// Statistics
int application_get_count_by_status(ApplicationList *list, int status);
int application_get_pending_count(ApplicationList *list);
int application_get_approved_count(ApplicationList *list);

#endif // APPLICATION_MANAGER_H
