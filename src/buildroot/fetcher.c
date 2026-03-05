#include "fetcher.h"
#include "../utils/logger.h"
#include "../utils/path_utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static int has_command(const char *cmd) {
    char check[256];
#ifdef _WIN32
    snprintf(check, sizeof(check), "where %s >nul 2>&1", cmd);
#else
    snprintf(check, sizeof(check), "command -v %s >/dev/null 2>&1", cmd);
#endif
    return system(check) == 0;
}

static int download_with_wget(const char *url, const char *output) {
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "wget -c \"%s\" -O \"%s\"", url, output);
    log_info("Downloading with wget...");
    return system(cmd);
}

static int download_with_curl(const char *url, const char *output) {
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "curl -L -o \"%s\" \"%s\"", output, url);
    log_info("Downloading with curl...");
    return system(cmd);
}

static int extract_tarball(const char *tarball, const char *dest_dir) {
    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "tar xf \"%s\" -C \"%s\"", tarball, dest_dir);
    log_info("Extracting tarball...");
    return system(cmd);
}

int buildroot_fetch(const char *root_dir, const char *version) {
    if (!root_dir || !version) {
        log_error("Invalid parameters for buildroot_fetch");
        return -1;
    }

    char tar_name[256];
    snprintf(tar_name, sizeof(tar_name), "buildroot-%s.tar.gz", version);

    char url[512];
    snprintf(url, sizeof(url), "https://buildroot.org/downloads/%s", tar_name);

    char *tar_path = path_join(root_dir, tar_name);
    if (!tar_path) {
        log_error("Failed to construct tar path");
        return -1;
    }

    log_info("Fetching Buildroot %s...", version);
    log_info("URL: %s", url);
    log_info("Destination: %s", root_dir);

    int download_result = -1;
    if (has_command("wget")) {
        download_result = download_with_wget(url, tar_path);
    } else if (has_command("curl")) {
        download_result = download_with_curl(url, tar_path);
    } else {
        log_error("Neither wget nor curl is available. Cannot download Buildroot.");
        free(tar_path);
        return -1;
    }

    if (download_result != 0) {
        log_error("Download failed");
        free(tar_path);
        return -1;
    }

    int extract_result = extract_tarball(tar_path, root_dir);

    remove(tar_path);
    free(tar_path);

    if (extract_result != 0) {
        log_error("Extraction failed");
        return -1;
    }

    log_info("Buildroot %s fetched successfully", version);
    return 0;
}
