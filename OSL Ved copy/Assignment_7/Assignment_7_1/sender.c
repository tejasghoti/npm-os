#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

struct msg {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key = ftok(".", 65);
    int msgid = msgget(key, 0666 | IPC_CREAT);

    struct msg message;
    int type = 1; // Start from type 1

    while (1) {
        printf("Enter message (or 'exit' to quit): ");
        fgets(message.msg_text, sizeof(message.msg_text), stdin);
        message.msg_text[strcspn(message.msg_text, "\n")] = '\0'; // remove newline

        if (strcmp(message.msg_text, "exit") == 0)
            break;

        message.msg_type = type++; // Assign different message type each time
        msgsnd(msgid, &message, sizeof(message.msg_text), 0);

        printf("Message of type %ld sent.\n", message.msg_type);
    }

    return 0;
}