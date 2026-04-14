/*
 * Parte 2 - Recepcao nao bloqueante
 *
 * O receptor abre a fila em modo nao bloqueante (O_NONBLOCK) e tenta
 * receber uma mensagem quando a fila esta vazia.
 * mq_receive() retorna imediatamente com erro EAGAIN.
 *
 * Para testar:
 *   Terminal 1: ./build/receiver_nonblocking   (retorna imediatamente)
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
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

    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_RDONLY | O_NONBLOCK, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("receiver_nonblocking: mq_open");
        return EXIT_FAILURE;
    }

    char buffer[MAX_MSG_SIZE];

    printf("receiver_nonblocking: tentando receber (nao bloqueante)...\n");

    ssize_t bytes = mq_receive(mq, buffer, MAX_MSG_SIZE, NULL);
    if (bytes == -1) {
        if (errno == EAGAIN)
            printf("receiver_nonblocking: fila vazia — retorno imediato (EAGAIN)\n");
        else
            perror("receiver_nonblocking: mq_receive");

        mq_close(mq);
        mq_unlink(QUEUE_NAME);
        return EXIT_FAILURE;
    }

    printf("receiver_nonblocking: recebeu \"%s\" (%zd bytes)\n", buffer, bytes);

    mq_close(mq);
    mq_unlink(QUEUE_NAME);
    return EXIT_SUCCESS;
}
