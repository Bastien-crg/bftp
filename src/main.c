#include <stdbool.h>
#include <stdio.h>
#include "client.h"
#include "server.h"
#include <getopt.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    int opt;
    bool send_flag = false;
    char *file_path = NULL;

    struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {"file", required_argument, 0, 'f'},
        {"send", no_argument, 0, 's'},
        {"receive", no_argument, 0, 'r'},
        {0, 0, 0, 0}
    };


    while ((opt = getopt_long(argc, argv, "srhf:", long_options, NULL)) != -1) {
        switch (opt) {
            case 0:
                break;

            case 'h':
                printf("Usage: %s [-h | --help] [-f fichier | --file=file_path] [-s | --send] [-r | --receive]\n", argv[0]);
                return 0;

            case 'f':
                file_path = optarg;
                break;

            case 's':
                send_flag = true;
                break;

            case 'r':
                send_flag = false;
                break;

            case '?':
                return 1;

            default:
                abort();
        }
    }



    if (send_flag) {
        if (!file_path) {
            perror("No file path\n");
            return 1;
        }
        printf("Send mode\n");
        client(file_path);
    } else {
        printf("Receive mode\n");
        server();

    }



    return 0;
}
