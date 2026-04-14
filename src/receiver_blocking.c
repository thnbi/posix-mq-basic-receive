/*
 * Parte 1 - Recepcao bloqueante
 *
 * O receptor chama mq_receive() antes do transmissor enviar.
 * A chamada bloqueia ate que uma mensagem esteja disponivel na fila.
 *
 * Para testar:
 *   Terminal 1: ./build/receiver_blocking
 *   Terminal 2: ./build/sender
 */

#include <stdio.h>
#include <stdlib.h>
#include <mqueue.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "common.h"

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
        perror("receiver_blocking: mq_open");
        return EXIT_FAILURE;
    }

    char buffer[MAX_MSG_SIZE];

    printf("receiver_blocking: aguardando mensagem (bloqueante)...\n");

    ssize_t bytes = mq_receive(mq, buffer, MAX_MSG_SIZE, NULL);
    if (bytes == -1) {
        perror("receiver_blocking: mq_receive");
        mq_close(mq);
        return EXIT_FAILURE;
    }

    printf("receiver_blocking: recebeu \"%s\" (%zd bytes)\n", buffer, bytes);

    mq_close(mq);
    mq_unlink(QUEUE_NAME);
    return EXIT_SUCCESS;
}
