#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

// Function to get the appropriate shell path
const char* get_shell_path() {
    // Try Android shell first
    if (access("/system/bin/sh", X_OK) == 0) {
        return "/system/bin/sh";
    }
    // Fall back to standard Linux shell
    else if (access("/bin/bash", X_OK) == 0) {
        return "/bin/bash";
    }
    // Final fallback
    else if (access("/bin/sh", X_OK) == 0) {
        return "/bin/sh";
    }
    // If no shell is found
    return NULL;
}

int main(int argc, char *argv[]) {
    uid_t current_uid = getuid();
    uid_t target_uid = 0; // root
    
    // Get the appropriate shell path
    const char *shell_path = get_shell_path();
    if (shell_path == NULL) {
        fprintf(stderr, "Error: No suitable shell found\n");
        return EXIT_FAILURE;
    }
    
    // If we're already root, just execute the requested command/shell
    if (current_uid == target_uid) {
        if (argc > 1) {
            execvp(argv[1], &argv[1]);
            perror("execvp");
            return EXIT_FAILURE;
        } else {
            execl(shell_path, shell_path, NULL);
            perror("execl");
            return EXIT_FAILURE;
        }
    }
    
    // Not root yet - attempt to gain root privileges
    if (setgid(target_uid) != 0) {
        perror("setgid");
        return EXIT_FAILURE;
    }
    
    if (setuid(target_uid) != 0) {
        perror("setuid");
        return EXIT_FAILURE;
    }
    
    // Verify we now have root privileges
    if (getuid() != target_uid) {
        fprintf(stderr, "Failed to gain root privileges\n");
        return EXIT_FAILURE;
    }
    
    // Execute the requested command or shell
    if (argc > 1) {
        execvp(argv[1], &argv[1]);
        perror("execvp");
        return EXIT_FAILURE;
    } else {
        // Set a custom prompt to indicate root shell
        setenv("PS1", "# ", 1);
        execl(shell_path, shell_path, NULL);
        perror("execl");
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}
