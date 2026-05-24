#include <login.h>
#include <dbg.h>

static inline int check_username(users_map * map, char *username)
{
    for (int i = 0; i < DArray_count(map->buckets); i++) {
        DArray *bucket = DArray_get(map->buckets, i);
        if (bucket) {
            for (int j = 0; j < DArray_end(bucket); j++) {
                user_node *node = DArray_get(bucket, j);
                char *current_name = ((user_details *)node->data)->username;
                if (strcmp(username, current_name) == 0) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

int create_account(users_map * map, char *username, void *password, char *age, char *nationality)
{
    user_details *user_data = malloc(sizeof(user_details));
    user_data->username = malloc(20);
    user_data->password = malloc(20);
    user_data->age = malloc(4);
    user_data->nationality = malloc(20);
    //check_mem(user_data);
    if (user_data == NULL) {
        printf("Mem alloc error.\n");
        free(user_data);
        return -2;
    }
    user_data->username = username;
    user_data->password = password;
    user_data->age = age;
    user_data->nationality = nationality;

    int result = hashmap_set(map, password, user_data);
    if (result == -1) {
        printf("Failed to create account!\n");
        return result;
    }
    printf("Account created successfully!\n");
    return result;
}

int login_to_account(users_map * map, char *username, void *password)
{
    int user_exist = check_username(map, username);
    if (user_exist == -1) {
        printf("Username not found!\n");
        return -2;
    }

    user_details *user_info = NULL;
    user_info = hashmap_get(map, password);
    if (user_info == NULL) {
        printf("Login attempt failed! Please try again with correct password.\n");
        return -1;
    }
    /*
    while (user_info == NULL) {
        user_info = hashmap_get(map, password);
        if (user_info == NULL) printf("Login attempt failed! Please try again with correct password.\n");
    }
    */
    printf("Successfully logged in.\n");
    printf("Your account details: \n");
    printf("Username: %s\n", ((user_details *)user_info)->username);
    printf("Age: %s\n", ((user_details *)user_info)->age);
    printf("Nationality: %s\n", ((user_details *)user_info)->nationality);
    return 0;
}

int delete_account(users_map * map, char *username, void *password)
{
    int user_exist = check_username(map, username);
    if (user_exist == -1) {
        printf("Username not found!\n");
        return -2;
    }

    user_details *user_info = NULL;
    user_info = hashmap_delete(map, password);
    if (user_info == NULL) {
        printf("Deletion attempt failed! Please try again with correct password.\n");
        return -1;
    }
    /*
    while (user_info == NULL) {
        user_info = hashmap_delete(map, password);
        if (user_info == NULL) printf("Deletion attempt failed! Please try again with correct password.\n");
    }
    */
    printf("Deleted account details: \n");
    printf("Username: %s\n", ((user_details *)user_info)->username);
    printf("Age: %s\n", ((user_details *)user_info)->age);
    printf("Nationality: %s\n", ((user_details *)user_info)->nationality);
    return 0;
}

int change_password(users_map * map, char *username, void *old_password, void *new_password)
{
    int user_exist = check_username(map, username);
    if (user_exist == -1) {
        printf("Username not found!\n");
        return -2;
    }

    user_details *result = hashmap_get(map, old_password);
    if (result == NULL) {
        printf("Change attempt failed! Please try again with correct password.\n");
        return -3;
    }
    result->password = new_password;
    
    int reset = hashmap_set(map, new_password, result);
    if (reset == -1) {
        printf("Setting new password failed!\n");
        return -4;
    } 
    user_details *deleted = hashmap_delete(map, old_password);
    if (deleted == NULL) {
        printf("Change attempt failed! Please try again with correct password.\n");
        return -3;
    }
    result = hashmap_get(map, new_password);
    if (result == NULL) {
        printf("Failed to get changed account!\n");
        return -5;
    }

    char result_name[100];
    printf("A.\n");
    strcpy(result_name, result->username);
    if (strcmp(username, result_name) != 0) {
        printf("Failed to change password!\n");
        return -1;
    }
    // while loop here for multiple attempts
    /*
    while (strcmp(username, result_name) != 0) {
        printf("Failed to change password! Please try again.");
        result = hashmap_get(map, new_password);
        result_name = result->username;
    }
    */
    printf("Password successfully reset!\n");
    return 0;
}

void list_users(users_map * map)
{
    for (int i = 0; i < DArray_count(map->buckets); i++) {
        DArray *bucket = DArray_get(map->buckets, i);
        if (bucket) {
            for (int j = 0; j < DArray_end(bucket); j++) {
                //printf("Next. %d\n", j);
                user_node *node = DArray_get(bucket, j);
                char *user = ((user_details *)node->data)->username; 
                printf("User %d: %s\n", j+1, user);
            }
        }
    }
}


// Check how to use strcmp. Done. Use bstrings later.
// Better failure message for change_password. 
// Likely causes of errors for failures.
// Put in loops for change password, login, delete. Done
// Find a way to assign password with const keyword in use.
//
// changing password logic is off. The get bit. Current approach: delete old account, create new account. Not clean.
// Find a way to access the same bucket with a different key.
// j is not increasing. How?????
