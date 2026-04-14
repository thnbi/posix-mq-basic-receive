/*
 * Parte 3 - Recepcao com timeout
 *
 * O receptor utiliza mq_timedreceive() com um tempo limite de 3 segundos.
 * O transmissor deve ser iniciado com delay maior que 3s para que o
 * timeout expire antes da mensagem chegar.
 *
 * Para testar (timeout expira):
 *   Terminal 1: ./build/receiver_timeout
 *   Terminal 2: ./build/sender 5
 *
 * Para testar (mensagem chega a tempo):
 *   Terminal 1: ./build/receiver_timeout
 *   Terminal 2: ./build/sender 1
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <mqueue.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "common.h"

#define TIMEOUT_SEC 3

int main(void)
{
    struct mq_attr attr = {
        .mq_flags   = 0,
        .mq_maxmsg  = MAX_MSGS,
        .mq_msgsize = MAX_MSG_SIZE,
        .mq_curmsgs = 0,
    };

    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_RDONLY, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("receiver_timeout: mq_open");
        return EXIT_FAILURE;
    }

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += TIMEOUT_SEC;

    char buffer[MAX_MSG_SIZE];

    printf("receiver_timeout: aguardando mensagem (timeout = %d s)...\n", TIMEOUT_SEC);

    ssize_t bytes = mq_timedreceive(mq, buffer, MAX_MSG_SIZE, NULL, &ts);
    if (bytes == -1) {
        if (errno == ETIMEDOUT)
            printf("receiver_timeout: tempo limite expirou (%d s) — nenhuma mensagem recebida\n",
                   TIMEOUT_SEC);
        else
            perror("receiver_timeout: mq_timedreceive");

        mq_close(mq);
        mq_unlink(QUEUE_NAME);
        return EXIT_FAILURE;
    }

    printf("receiver_timeout: recebeu \"%s\" (%zd bytes)\n", buffer, bytes);

    mq_close(mq);
    mq_unlink(QUEUE_NAME);
    return EXIT_SUCCESS;
}
