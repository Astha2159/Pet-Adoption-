#include "pet_manager.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

static int pet_id_counter = 1;

int pet_add_new(PetList *list, const char *name, const char *type, const char *breed, 
                int age_years, int age_months, const char *gender, const char *location, 
                const char *image_url) {
    if (list == NULL || name == NULL || type == NULL || breed == NULL || 
        gender == NULL || location == NULL) {
        return -1; // Invalid parameters
    }
    
    Pet new_pet;
    new_pet.pet_id = pet_id_counter++;
    strncpy(new_pet.name, name, MAX_NAME - 1);
    new_pet.name[MAX_NAME - 1] = '\0';
    
    strncpy(new_pet.type, type, 49);
    new_pet.type[49] = '\0';
    
    strncpy(new_pet.breed, breed, MAX_BREED - 1);
    new_pet.breed[MAX_BREED - 1] = '\0';
    
    new_pet.age_years = age_years;
    new_pet.age_months = age_months;
    
    strncpy(new_pet.gender, gender, MAX_GENDER - 1);
    new_pet.gender[MAX_GENDER - 1] = '\0';
    
    strncpy(new_pet.location, location, MAX_LOCATION - 1);
    new_pet.location[MAX_LOCATION - 1] = '\0';
    
    strncpy(new_pet.image_url, image_url, MAX_IMAGE_URL - 1);
    new_pet.image_url[MAX_IMAGE_URL - 1] = '\0';
    
    new_pet.is_adopted = 0;
    new_pet.created_at = time(NULL);
    new_pet.updated_at = time(NULL);
    
    pet_list_add(list, new_pet);
    return new_pet.pet_id;
}

Pet* pet_get_by_id(PetList *list, int pet_id) {
    return pet_list_find_by_id(list, pet_id);
}

Pet* pet_get_by_name(PetList *list, const char *name) {
    if (list == NULL || name == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].name, name) == 0) {
            return &list->items[i];
        }
    }
    return NULL;
}

int pet_delete(PetList *list, int pet_id) {
    if (list == NULL) return -1;
    
    Pet *pet = pet_list_find_by_id(list, pet_id);
    if (pet == NULL) return -1; // Pet not found
    
    pet_list_remove(list, pet_id);
    return 0; // Success
}

int pet_mark_adopted(PetList *list, int pet_id) {
    if (list == NULL) return -1;
    
    Pet *pet = pet_list_find_by_id(list, pet_id);
    if (pet == NULL) return -1;
    
    pet->is_adopted = 1;
    pet->updated_at = time(NULL);
    return 0;
}

int pet_update(PetList *list, int pet_id, Pet updated_pet) {
    if (list == NULL) return -1;
    
    Pet *pet = pet_list_find_by_id(list, pet_id);
    if (pet == NULL) return -1;
    
    // Update fields while preserving ID and creation time
    int saved_id = pet->pet_id;
    time_t saved_created = pet->created_at;
    
    *pet = updated_pet;
    pet->pet_id = saved_id;
    pet->created_at = saved_created;
    pet->updated_at = time(NULL);
    
    return 0;
}

int pet_load_from_file(PetList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(PET_DATA_FILE, "rb");
    if (file == NULL) {
        return -1; // File doesn't exist (normal for first run)
    }
    
    Pet pet;
    int count = 0;
    
    while (fread(&pet, sizeof(Pet), 1, file) == 1) {
        pet_list_add(list, pet);
        if (pet.pet_id >= pet_id_counter) {
            pet_id_counter = pet.pet_id + 1;
        }
        count++;
    }
    
    fclose(file);
    return count;
}

int pet_save_to_file(PetList *list) {
    if (list == NULL) return -1;
    
    FILE *file = fopen(PET_DATA_FILE, "wb");
    if (file == NULL) {
        printf("Error: Cannot create pet data file\n");
        return -1;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (fwrite(&list->items[i], sizeof(Pet), 1, file) != 1) {
            fclose(file);
            return -1;
        }
    }
    
    fclose(file);
    return list->count;
}

int pet_get_available_count(PetList *list) {
    if (list == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].is_adopted == 0) {
            count++;
        }
    }
    return count;
}

Pet** pet_filter_by_type(PetList *list, const char *type, int *count) {
    if (list == NULL || type == NULL || count == NULL) return NULL;
    
    Pet **results = (Pet **)malloc(sizeof(Pet *) * list->count);
    if (results == NULL) return NULL;
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].type, type) == 0) {
            results[*count] = &list->items[i];
            (*count)++;
        }
    }
    
    return results;
}

Pet** pet_filter_by_breed(PetList *list, const char *breed, int *count) {
    if (list == NULL || breed == NULL || count == NULL) return NULL;
    
    Pet **results = (Pet **)malloc(sizeof(Pet *) * list->count);
    if (results == NULL) return NULL;
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->items[i].breed, breed) == 0) {
            results[*count] = &list->items[i];
            (*count)++;
        }
    }
    
    return results;
}

Pet** pet_get_available(PetList *list, int *count) {
    if (list == NULL || count == NULL) return NULL;
    
    Pet **results = (Pet **)malloc(sizeof(Pet *) * list->count);
    if (results == NULL) return NULL;
    
    *count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].is_adopted == 0) {
            results[*count] = &list->items[i];
            (*count)++;
        }
    }
    
    return results;
}
