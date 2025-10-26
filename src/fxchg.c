/*
 * MIT License
 *
 * Copyright (c) 2025 Socca Systems
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>   // For AT_FDCWD

/**
 * @brief Performs an atomic exchange of two file paths using the renameat2 glibc wrapper.
 *
 * @param oldpath The path to the first file.
 * @param newpath The path to the second file.
 * @return 0 on success, -1 on failure (and sets errno).
 */
int atomic_exchange(const char *path1, const char *path2) {
    int ret = renameat2(
        AT_FDCWD,   // olddirfd: Current working directory
        path1,      // oldpath: Path to file 1
        AT_FDCWD,   // newdirfd: Current working directory
        path2,      // newpath: Path to file 2
        RENAME_EXCHANGE // flags: Exchange the files
    );

    if (ret == -1) {
        // Errno is set by the library/kernel.
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file1_path> <file2_path>\n", argv[0]);
        fprintf(stderr, "Atomically exchanges file1 and file2.\n");
        return EXIT_FAILURE;
    }

    const char *file1 = argv[1];
    const char *file2 = argv[2];

    if (atomic_exchange(file1, file2) == 0) {
        return EXIT_SUCCESS;
    } else {
        if (errno == ENOSYS) {
            fprintf(stderr, "Error: The renameat2 syscall or RENAME_EXCHANGE flag is not supported by your kernel.\n");
        } else if (errno == EXDEV) {
            fprintf(stderr, "Error: Files must reside on the same filesystem for atomic exchange.\n");
        } else {
            perror("Error during atomic file exchange");
        }
        return EXIT_FAILURE;
    }
}

