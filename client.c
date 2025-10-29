#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SERVER_IP "127.0.0.1"

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Ошибка создания сокета \n");
        return -1;
    }
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        printf("\nНеверный адрес\n");
        return -1;
    }
    
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nОшибка подключения \n");
        return -1;
    }
    
    printf("Подключено к серверу!\n");
    
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        
        int valread = read(sock, buffer, BUFFER_SIZE);
        if (valread > 0) {
            printf("%s\n", buffer);
            if(strcmp(buffer, "quit") == 0){
                break;
            }
            else{
                printf("Сервер: %s\n", buffer);
                
                memset(buffer, 0, BUFFER_SIZE);

                printf("Вы: ");
                fgets(buffer, BUFFER_SIZE, stdin);
                
                buffer[strcspn(buffer, "\n")] = 0;
                
                send(sock, buffer, strlen(buffer), 0);
                if (strcmp(buffer, "quit") == 0) {    
                    break;
                }
            }
        }
    }
    
    printf("Завершение работы клиента...\n");
    close(sock);
    
    return 0;
}
