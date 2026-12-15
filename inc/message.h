#ifndef MESSAGE_H
#define MESSAGE_H

# include <stddef.h>

    #ifndef MSG_LENGHT
        #define MSG_LENGTH 128
    #endif

    #ifndef MSG_QUEUE_SIZE
        #define MSG_QUEUE_SIZE 32
    #endif

typedef struct  s_message {
    long    mtype;
    char    mtext[MSG_LENGTH];
}   t_message;


typedef struct  s_message_queue {
    struct t_message   *messages[MSG_QUEUE_SIZE];
    size_t              front;
    size_t              back;
}   t_message_queue;



#endif
