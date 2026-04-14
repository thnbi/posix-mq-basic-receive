#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include "common.h"

int main(int argc, char *argv[])
{
    int delay = 0;

    if (argc > 1)
        delay = atoi(argv[1]);

    struct mq_attr attr = {
        .mq_flags   = 0,
        .mq_maxmsg  = MAX_MSGS,
        .mq_msgsize = MAX_MSG_SIZE,
        .mq_curmsgs = 0,
    };

    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("sender: mq_open");
        return EXIT_FAILURE;
    }

    if (delay > 0) {
        printf("sender: aguardando %d segundos antes de enviar...\n", delay);
        sleep(delay);
    }

    const char *msg = "Temperatura=29.5";

    printf("sender: enviando \"%s\"\n", msg);

    if (mq_send(mq, msg, strlen(msg) + 1, 0) == -1) {
        perror("sender: mq_send");
        mq_close(mq);
        return EXIT_FAILURE;
    }

    printf("sender: mensagem enviada com sucesso\n");

    mq_close(mq);
    return EXIT_SUCCESS;
}
