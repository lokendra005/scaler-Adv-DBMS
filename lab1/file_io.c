/*
 * Lab 1: File Handling Using System Calls in Linux
 * Student: Lokendra Singh Rajawat (23bcs10075)
 *
 * Demonstrates file I/O using raw POSIX/Linux system calls:
 *   open(), read(), write(), close()
 * Does NOT use fopen(), fread(), fwrite(), or any stdio functions
 * for file operations.
 */

#include <fcntl.h>      /* open(), O_RDONLY, O_WRONLY, O_APPEND, O_CREAT */
#include <unistd.h>     /* read(), write(), close(), STDOUT_FILENO        */
#include <sys/types.h>  /* ssize_t                                        */
#include <errno.h>      /* errno                                          */
#include <string.h>     /* strerror()                                     */
#include <stdio.h>      /* perror(), printf() — only for terminal output  */

#define FILENAME   "file.txt"
#define BUF_SIZE   512

/* Helper: write a C string to STDOUT using the write() syscall */
static void print_str(const char *msg) {
    write(STDOUT_FILENO, msg, strlen(msg));
}

/* Helper: print a decimal number to STDOUT using write() */
static void print_ssize(ssize_t n) {
    char buf[24];
    int  i   = 0;
    int  neg = 0;

    if (n < 0) { neg = 1; n = -n; }
    if (n == 0) { buf[i++] = '0'; }
    while (n > 0) { buf[i++] = '0' + (n % 10); n /= 10; }
    if (neg) buf[i++] = '-';

    /* reverse */
    for (int l = 0, r = i - 1; l < r; l++, r--) {
        char tmp = buf[l]; buf[l] = buf[r]; buf[r] = tmp;
    }
    buf[i] = '\0';
    write(STDOUT_FILENO, buf, i);
}

int main(void)
{
    int     fd;
    ssize_t bytes;
    char    buf[BUF_SIZE];

    /* ------------------------------------------------------------------ */
    /* STEP 1: Open the file for reading                                   */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 1: Opening file for reading ===\n");

    fd = open(FILENAME, O_RDONLY);
    if (fd == -1) {
        perror("open() failed [read]");
        return 1;
    }

    print_str("File '");
    print_str(FILENAME);
    print_str("' opened successfully.\n");
    print_str("File descriptor assigned by OS: ");
    print_ssize((ssize_t)fd);
    print_str("\n");

    /* ------------------------------------------------------------------ */
    /* STEP 2: Read data from the file                                     */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 2: Reading up to 512 bytes ===\n");

    bytes = read(fd, buf, BUF_SIZE - 1);   /* leave room for '\0' */
    if (bytes == -1) {
        perror("read() failed");
        close(fd);
        return 1;
    }

    buf[bytes] = '\0';   /* null-terminate for safe printing */

    print_str("--- File Contents ---\n");
    write(STDOUT_FILENO, buf, bytes);       /* print raw bytes via syscall */
    print_str("--- End of Contents ---\n");
    print_str("Total bytes read: ");
    print_ssize(bytes);
    print_str("\n");

    /* ------------------------------------------------------------------ */
    /* STEP 3: Close the file                                              */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 3: Closing file (read mode) ===\n");

    if (close(fd) == -1) {
        perror("close() failed [read]");
        return 1;
    }
    print_str("File descriptor ");
    print_ssize((ssize_t)fd);
    print_str(" closed successfully.\n");

    /* ------------------------------------------------------------------ */
    /* STEP 4: Re-open the file in append mode                             */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 4: Opening file in append mode ===\n");

    fd = open(FILENAME, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (fd == -1) {
        perror("open() failed [append]");
        return 1;
    }

    print_str("File '");
    print_str(FILENAME);
    print_str("' reopened in append mode.\n");
    print_str("New file descriptor: ");
    print_ssize((ssize_t)fd);
    print_str("\n");

    /* ------------------------------------------------------------------ */
    /* STEP 5: Write / append data to the file                             */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 5: Appending data to the file ===\n");

    const char *append_msg =
        "[APPENDED] This line was added using the write() system call "
        "with O_APPEND flag — no existing data was overwritten.\n";

    bytes = write(fd, append_msg, strlen(append_msg));
    if (bytes == -1) {
        perror("write() failed");
        close(fd);
        return 1;
    }

    print_str("Data appended successfully.\n");
    print_str("Total bytes written: ");
    print_ssize(bytes);
    print_str("\n");

    /* ------------------------------------------------------------------ */
    /* STEP 6: Close the file again                                        */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 6: Closing file (append mode) ===\n");

    if (close(fd) == -1) {
        perror("close() failed [append]");
        return 1;
    }
    print_str("File descriptor ");
    print_ssize((ssize_t)fd);
    print_str(" closed. All resources released.\n");

    /* ------------------------------------------------------------------ */
    /* STEP 7: Verify — re-read the file to show appended content          */
    /* ------------------------------------------------------------------ */
    print_str("\n=== Step 7: Verification — reading full file after append ===\n");

    fd = open(FILENAME, O_RDONLY);
    if (fd == -1) {
        perror("open() failed [verify]");
        return 1;
    }

    bytes = read(fd, buf, BUF_SIZE - 1);
    if (bytes == -1) {
        perror("read() failed [verify]");
        close(fd);
        return 1;
    }
    buf[bytes] = '\0';

    print_str("--- Updated File Contents ---\n");
    write(STDOUT_FILENO, buf, bytes);
    print_str("--- End ---\n");
    print_str("Total bytes in file: ");
    print_ssize(bytes);
    print_str("\n");

    close(fd);

    print_str("\n=== All operations completed successfully. ===\n\n");
    return 0;
}
