#ifndef PET_MANAGER_H
#define PET_MANAGER_H

#include "data_structures.h"

// Pet file storage
#define PET_DATA_FILE "data/pets.dat"

// Function declarations
int pet_add_new(PetList *list, const char *name, const char *type, const char *breed, 
                int age_years, int age_months, const char *gender, const char *location, 
                const char *image_url);

Pet* pet_get_by_id(PetList *list, int pet_id);
Pet* pet_get_by_name(PetList *list, const char *name);
int pet_delete(PetList *list, int pet_id);
int pet_mark_adopted(PetList *list, int pet_id);
int pet_update(PetList *list, int pet_id, Pet updated_pet);

// File I/O operations
int pet_load_from_file(PetList *list);
int pet_save_to_file(PetList *list);
int pet_get_available_count(PetList *list);

// Filtering and search
Pet** pet_filter_by_type(PetList *list, const char *type, int *count);
Pet** pet_filter_by_breed(PetList *list, const char *breed, int *count);
Pet** pet_get_available(PetList *list, int *count);

#endif // PET_MANAGER_H
