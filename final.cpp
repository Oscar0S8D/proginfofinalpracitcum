#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <stdio.h>
#include <winsock2.h>  
#include <ws2tcpip.h>
#include <string.h>
#include <stdlib.h>

#pragma comment (lib, "Ws2_32.lib")

#define PORT_NUM "20025"
#define BUT_LEN 4096

DWORD WINAPI Task(LPVOID lpParam);
void function1(char*);
void function2(char*);
void function3(char*);
void function4();

int main() {
	WSADATA wsaData;
	int iResult;
	SOCKET serversocket = INVALID_SOCKET;
	SOCKET clientsocket = INVALID_SOCKET;

	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		printf("WSAStartup failed %d\n", iResult);
		return 1;
	}

	struct addrinfo* result = NULL;
	struct addrinfo hints;
	ZeroMemory(&hints, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;

	iResult = getaddrinfo("0.0.0.0", PORT_NUM, &hints, &result);
	if (iResult != 0) {
		printf("getaddrinfo failed %d\n", iResult);
		WSACleanup();
		return 1;
	}

	serversocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
	if (serversocket == INVALID_SOCKET) {
		printf("socket failed %d\n", WSAGetLastError());
		WSACleanup();
		return 1;
	}

	iResult = bind(serversocket, result->ai_addr, result->ai_addrlen);
	if (iResult == SOCKET_ERROR) {
		printf("bind failed %d\n", WSAGetLastError());
		WSACleanup();
		freeaddrinfo(result);
		closesocket(serversocket);
		return 1;
	}
	freeaddrinfo(result);

	iResult = listen(serversocket, SOMAXCONN);
	if (iResult == SOCKET_ERROR) {
		printf("listen failed %d\n", WSAGetLastError());
		WSACleanup();
		closesocket(serversocket);
		return 1;
	}

	while (serversocket) {
		printf("Waiting for client connection ...\n");
		;		clientsocket = accept(serversocket, NULL, NULL);
		if (clientsocket == INVALID_SOCKET) {
			printf("Accept failed with error %d\n", WSAGetLastError());
			closesocket(serversocket);
			WSACleanup();
			return 1;
		}

		HANDLE hThread = CreateThread(NULL, 0, Task, &clientsocket, 0, NULL);
		if (hThread == NULL) {
			printf("CreateThread failed\n");
			return 1;
		}

	}
	WSACleanup();
}
void function1(char* input) {
	double var = 25.62;
	char *bufferA = (char *)malloc(1000);
	strcpy(bufferA, input);
}
void function2(char* input) {
	char bufferS[1000];
	strcpy(bufferS, input);
}
void function3(char* input) {
	char bufferX[] = "This is a test message stored in the stack memory...";
	int bufferY[100];
	strcpy(bufferX, input);
}
void funciton4() {
	__asm {
		jmp esp
		jmp esp
	}
}
DWORD WINAPI Task(LPVOID lpParam) {
	SOCKET* clientsocket_ptr = (SOCKET*)lpParam;
	SOCKET clientsocket = *clientsocket_ptr;
	char empty[2000];
	int bytesSent = 0;
	char recvbuf[BUT_LEN];
	while (1) {
		bytesSent = send(clientsocket, "Welcome to Final Server!", 24, 0);
		if (bytesSent == SOCKET_ERROR) {
			printf("Send failed with error %d\n", WSAGetLastError());
			closesocket(clientsocket);
			return 1;
		}
		ZeroMemory(recvbuf, BUT_LEN);
		int bytesReceived = recv(clientsocket, recvbuf, BUT_LEN, 0);
		if (bytesReceived == SOCKET_ERROR) {
			printf("Recv failed %d\n", WSAGetLastError());
			return 1;
		}
		else if (bytesReceived == 0) {
			printf("Closing connections ....");
			break;
		}
		else {
			//printf("Received: %s\n", recvbuf);
			bytesSent = 0;
			char* buf = (char*)malloc(2000);
			ZeroMemory(buf, 2000);
			if (strncmp(recvbuf, "BLCK", 4) == 0) {
				strncpy(buf, recvbuf, 2000);
				function1(buf);
				const char* message = "BLCK COMPLETE!";
				bytesSent = send(clientsocket, message, strlen(message), 0);

			}
			else if (strncmp(recvbuf, "TKET", 4) == 0) {
				strncpy(buf, recvbuf, 1000);
				function2(buf);
				const char* message = "TKET COMPLETE!";
				bytesSent = send(clientsocket, message, strlen(message), 0);
			}
			else if (strncmp(recvbuf, "QUANT", 5) == 0) {
				strncpy(buf, recvbuf, 1000);
				function3(buf);
				const char* message = "QUANT COMPLETE!";
				bytesSent = send(clientsocket, message, strlen(message), 0);
			}
			else {
				const char* message = "INVALID MESSAGE!";
				bytesSent = send(clientsocket, message, strlen(message), 0);
			}
			if (bytesSent == SOCKET_ERROR) {
				printf("Send failed: %d\n", WSAGetLastError());
				closesocket(clientsocket);
				return 1;
			}

		}
	}
	shutdown(clientsocket, SD_SEND);
	closesocket(clientsocket);

}