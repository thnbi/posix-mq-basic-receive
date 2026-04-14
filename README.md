# posix-mqueue-receive-modes

Demonstracao dos tres modos de recepcao em filas de mensagens POSIX: bloqueante, nao bloqueante e com timeout.

## Conceito

Filas de mensagens POSIX permitem que processos independentes troquem dados sem compartilhar memoria. Um processo envia mensagens para uma fila identificada por um nome (como `/ex1_queue`) e outro processo le dessa mesma fila. Cada mensagem e preservada como uma unidade discreta, diferente de pipes onde os dados formam um fluxo continuo de bytes.

O comportamento do receptor ao tentar ler uma fila vazia depende do modo de abertura:

No modo **bloqueante**, a chamada `mq_receive()` suspende o processo ate que uma mensagem esteja disponivel. O processo nao consome CPU enquanto espera, pois o sistema operacional se encarrega de acorda-lo quando houver algo para ler.

No modo **nao bloqueante**, a fila e aberta com a flag `O_NONBLOCK`. Se nao houver mensagem disponivel, `mq_receive()` retorna imediatamente com o erro `EAGAIN`. Isso permite que o processo faca outras coisas em vez de ficar parado.

No modo **com timeout**, a chamada `mq_timedreceive()` aceita um tempo limite absoluto. O processo fica bloqueado ate que uma mensagem chegue ou o tempo expire, o que acontecer primeiro. Se o tempo expirar, a funcao retorna com o erro `ETIMEDOUT`.

## Estrutura

```
src/
  common.h                 constantes compartilhadas (nome da fila, tamanhos)
  sender.c                 processo transmissor com delay opcional
  receiver_blocking.c      recepcao bloqueante
  receiver_nonblocking.c   recepcao nao bloqueante
  receiver_timeout.c       recepcao com timeout de 3 segundos
Makefile
```

## Build

```
make
```

Os binarios sao gerados em `build/`.

## Como testar

**Parte 1: bloqueante.** Em um terminal execute `./build/receiver_blocking`. O processo vai ficar parado esperando. Em outro terminal execute `./build/sender`. O receiver recebe a mensagem e ambos encerram.

**Parte 2: nao bloqueante.** Execute `./build/receiver_nonblocking`. Como a fila esta vazia, o programa retorna imediatamente com a mensagem de erro EAGAIN.

**Parte 3: timeout.** Em um terminal execute `./build/receiver_timeout`. Ele espera ate 3 segundos. Para ver o timeout expirar, no outro terminal execute `./build/sender 5` (envia so depois de 5 segundos). Para ver a mensagem chegar a tempo, use `./build/sender 1`.

O sender aceita um argumento opcional que define quantos segundos ele espera antes de enviar a mensagem. Sem argumento, envia imediatamente.
