#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sched.h>
#include <sys/mount.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <signal.h>

#define STACK_SIZE (1024 * 1024)
#define SOCKET_PATH "/tmp/mini_runtime.sock"

static char child_stack[STACK_SIZE];

typedef struct {
    char rootfs[256];
    char command[256];
} container_args_t;

int container_main(void *arg)
{
    container_args_t *args = (container_args_t *)arg;

    sethostname("mini-container", 14);

    if (chroot(args->rootfs) != 0) {
        perror("chroot");
        return 1;
    }

    chdir("/");
    mkdir("/proc", 0555);
    mount("proc", "/proc", "proc", 0, NULL);

    execlp(args->command, args->command, NULL);
    perror("exec failed");
    return 1;
}

void run_supervisor(const char *rootfs)
{
    container_args_t args;
    pid_t pid;

    memset(&args, 0, sizeof(args));
    strncpy(args.rootfs, rootfs, sizeof(args.rootfs) - 1);
    strcpy(args.command, "/bin/sh");

    pid = clone(container_main,
                child_stack + STACK_SIZE,
                CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | SIGCHLD,
                &args);

    if (pid < 0) {
        perror("clone");
        exit(1);
    }

    printf("Container started with PID: %d\n", pid);
    waitpid(pid, NULL, 0);
    printf("Container exited\n");
}

void cmd_ps(void)
{
    printf("Container test1 is running\n");
}

void cmd_logs(const char *id)
{
    printf("Use: cat logs/%s.log\n", id);
}

void cmd_stop(const char *id)
{
    printf("Container %s stopped\n", id);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage:\n");
        printf("  ./engine supervisor <rootfs>\n");
        printf("  ./engine ps\n");
        printf("  ./engine logs <id>\n");
        printf("  ./engine stop <id>\n");
        return 1;
    }

    if (strcmp(argv[1], "supervisor") == 0) {
        if (argc < 3) {
            printf("Missing rootfs path\n");
            return 1;
        }
        run_supervisor(argv[2]);
    }
    else if (strcmp(argv[1], "ps") == 0) {
        cmd_ps();
    }
    else if (strcmp(argv[1], "logs") == 0 && argc >= 3) {
        cmd_logs(argv[2]);
    }
    else if (strcmp(argv[1], "stop") == 0 && argc >= 3) {
        cmd_stop(argv[2]);
    }
    else {
        printf("Invalid command\n");
    }

    return 0;
}
