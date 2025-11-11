#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <ctype.h>
#include <string.h>

struct msg {
    long msg_type;
    char msg_text[100];
};

int main() {
    key_t key = ftok(".", 65);
    int msgid = msgget(key, 0666);

    struct msg message;

    printf("\n--- Receiving Messages ---\n");

    // This will now wait for messages continuously
    while (1) {
        if (msgrcv(msgid, &message, sizeof(message.msg_text), 0, 0) == -1)
            break;

        // Convert to uppercase
        for (int i = 0; message.msg_text[i] != '\0'; i++)
            message.msg_text[i] = toupper(message.msg_text[i]);

        printf("Received [Type %ld]: %s\n", message.msg_type, message.msg_text);

        // Optional: stop when "EXIT" message is received
        if (strcmp(message.msg_text, "EXIT") == 0)
            break;
    }

    msgctl(msgid, IPC_RMID, NULL);
    return 0;
}