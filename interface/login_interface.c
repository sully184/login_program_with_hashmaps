#include <login.h>
#include <stdio.h>
#include <stdlib.h>

void save_to_file(users_map * map, char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < DArray_count(map->buckets); i++) {
        DArray *bucket = DArray_get(map->buckets, i);
        if (bucket) {
            for (int j = 0; j < DArray_end(bucket); j++) {
                user_node *node= DArray_get(bucket, j);
                user_details *user_info = ((user_details *)node->data);
                if (!user_info) return;
                fprintf(fp, "%s, %s, %s, %s\n", user_info->username, (char *)user_info->password, user_info->age, user_info->nationality);
            }
        }
    }
    fclose(fp);
}

// manual version of strdup
static inline char *safe_string(char unsafe_string[]) 
{
    char *new_string = malloc(strlen(unsafe_string) + 1);
    if (!new_string) {
        printf("Error allocating memory.\n");
        free(new_string);
        return NULL;
    }
    strcpy(new_string, unsafe_string);
    return new_string;
}
void user_create(users_map * map)
{
    char username[20];
    char password[20];
    char age[4];
    char nationality[20];

    //getchar();
    printf("Please enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    printf("Please enter your age: ");
    fgets(age, sizeof(age), stdin);
    age[strcspn(age, "\n")] = '\0';
    
    printf("Please enter your nationality: ");
    fgets(nationality, sizeof(nationality), stdin);
    nationality[strcspn(nationality, "\n")] = '\0';
    
    char *username1 = safe_string(username);
    char *password1 = safe_string(password);
    char *age1 = safe_string(age);
    char *nationality1 = safe_string(nationality);

    int result = create_account(map, username1, password1, age1, nationality1);
    if (result != 0) printf("Try again.\n");
}

void user_login(users_map * map)
{
    char username[20];
    //getchar();
    printf("Please enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    char password[20];
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';
    
    char *username1 = safe_string(username);
    char *password1 = safe_string(password);
    int result = login_to_account(map, username1, password1);
    if (result != 0) printf("Try again.\n");
}

void user_delete(users_map * map)
{
    char username[20];
    //getchar();
    printf("Please enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    char password[20];
    printf("Please enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';
    
    char *username1 = safe_string(username);
    char *password1 = safe_string(password);
    int result = delete_account(map, username1, password1);
    if (result != 0) printf("Try again.\n");
}

void user_change(users_map * map)
{
    char username[20];
    //getchar();
    printf("Please enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    char old_password[20];
    printf("Please enter your current password: ");
    fgets(old_password, sizeof(old_password), stdin);
    old_password[strcspn(old_password, "\n")] = '\0';
    
    char new_password[20];
    printf("Please enter your new password: ");
    fgets(new_password, sizeof(new_password), stdin);
    new_password[strcspn(new_password, "\n")] = '\0';
    
    char *username1 = safe_string(username);
    char *old_password1 = safe_string(old_password);
    char *new_password1 = safe_string(new_password);
    
    int result = change_password(map, username1, old_password1, new_password1);
    if (result != 0) printf("Try again.\n");
}

static inline void user_options(users_map * map, int option)
{
    switch(option) {
        case 1:
            user_create(map);
            break;
        case 2:
            user_login(map);
            break;
        case 3:
            user_delete(map);
            break;
        case 4:
            user_change(map);
            break;
        case 5:
            list_users(map);
            break;
    }
    printf("\n");
}

void console_interface(users_map * map)
{   
    char user_entry[10];
    printf("Enter your choice: ");
    fgets(user_entry, sizeof(user_entry), stdin);
    user_entry[strcspn(user_entry, "\n")] = '\0';
    int user_choice = strtol(user_entry, NULL, 10);
    
    while (user_choice > 7 || user_choice < 1) { 
        printf("Invalid choice, please try again: ");
        fgets(user_entry, sizeof(user_entry), stdin);
        user_entry[strcspn(user_entry, "\n")] = '\0';
        user_choice = strtol(user_entry, NULL, 10);
    }
    
    if (user_choice == 6) {
        printf("Exiting...\n");
        return;
    }
    user_options(map, user_choice);
    console_interface(map);
}

int file_line_counter(char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file for reading.\n");
        return -1;
    }

    int ch;
    int lines = 0;

    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') lines++;
    }

    fclose(fp);
    return lines;
}

static inline void trim_string(char *str)
{
    char *start = str;
    while (*start == '\n' || *start == '\r') {
        start++;
    }
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

int load_file(users_map * map, char *filename, int max)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file for reading.\n");
        return -1;
    }
    int count = 0;
    int fscanf_num = 0;
    
    while (count < max) {
        user_details *user_info = malloc(sizeof(user_details));
        user_info->username = malloc(20);
        user_info->password = malloc(20);
        user_info->age = malloc(4);
        user_info->nationality = malloc(20);
        
        if (!user_info) {
            printf("Error: user_info is NULL.\n");
            free(user_info);
            break;
        }

        fscanf_num = fscanf(fp, "%20[^,], %20[^,], %3[^,], %20[^\n]", 
                user_info->username, (char *)user_info->password, user_info->age, user_info->nationality);
        trim_string(user_info->username);
        
        if (fscanf_num != 4) {
            free(user_info);
            printf("fscanf is %d instead of 4.\n", fscanf_num);
            break;
        }
    
        int result = hashmap_set(map, user_info->password, user_info);
        if (result == -1) {
            printf("Failed to set!\n");
            free(user_info);
            break;
        }
        count++;
    }

    return count;
    fclose(fp);
}

users_map *map = NULL;

int main() {
    map = hashmap_create(NULL, NULL);
    
    char *filename = "interface/login_details.txt";
    int max = file_line_counter(filename);
    int load_status = load_file(map, filename, max);
    if (load_status == -1) {
        return 0;
    }
    
    printf("Hello user. Choose one of the following options.\n");
    printf("1 to create a new account.\n");
    printf("2 to log in to an existing account.\n");
    printf("3 to delete your account.\n");
    printf("4 to change your account's password.\n");
    printf("5 to list users.\n");
    printf("6 to exit.\n");
    
    console_interface(map);
    save_to_file(map, filename);
    hashmap_destroy(map);
    return 0;
}


// Functions: Create account, login to account, delete account, change password, list users. 
// Have admin privileges. Implement this later.
// Limit login fails to 5.

// Store passwords in a separate file from the other user data.
// Program crashes when a letter is entered, fix this.
// Store user input in char * after the fgets bit.
// Dangling stack pointers with char[] causing issues.
// Fixed by using a static inline function with char * and strcpy
// Stop using scanf, use safer option for user choice.
//
// Change password has issue, segfault. When same password with no used.
// Example: kimchi to kimchi22, kimmo to kimmo22. UB 

