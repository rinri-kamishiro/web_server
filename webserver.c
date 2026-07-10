#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <arpa/inet.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 8080
#define BUFFER_SIZE 4096

char filename[512];

void proxy_to_rails(int client_fd,  const char *request);

void send_response(
	int client_fd,
	const char *status,
	const char *content_type,
	const char *body
){
	char header[1024];
	int body_length = strlen(body);

	int header_length = 
	snprintf(
		header,
		sizeof(header),
		"HTTP/1.1 %s\r\n"
		"Content-Type: %s\r\n"
		"Content-Length: %d\r\n"
		"\r\n",
		status,
		content_type,
		body_length
	);
	write(client_fd, header, header_length);
	write(client_fd, body, body_length);
}

void send_404(int client_fd){
	send_response(
		client_fd,
		"404 Not Found",
		"text/html",
		"<html><body><h1>404 Not Found</h1></body></html>"
	);
}

void send_405(int client_fd){
	send_response(
		client_fd,
		"405 Not Found",
		"text/html",
		"<html><body><h1>405 Not Found</h1></body></html>"
	);
}
const char *get_content_type(const char *filename){
	const char *ext = strrchr(filename, '.');
	
	if (!ext){return "application/octet-stream";}

	if (strcmp(ext, ".html") == 0){ return "text/html";}
	if (strcmp(ext, ".html") == 0){ return "text/css";}
	if (strcmp(ext, ".html") == 0){ return "application/javascript";}

	if (strcmp(ext, ".html") == 0){ return "image/jpeg";}
	if (strcmp(ext, ".html") == 0){ return "image/png";}

	return "application/octet-steram";
}

void send_file(int client_fd, const char *filename){
	FILE *fp = fopen(filename, "r");
	if ( fp == NULL ){ send_404(client_fd); return;}

	char body[8192];

	size_t size = fread(
		body,
		1,
		sizeof(body) - 1,
		fp
	);

	body[size] = '\0';

	fclose(fp);

	send_response(
		client_fd,
		"200 OK",
		"get_content_type",
		body
	);
}
void handle_client(int client_fd){
	char buffer[BUFFER_SIZE];
	printf("%s,\n", buffer);
	int n = read(
		client_fd,
		buffer,
		sizeof(buffer)-1
	);

	if ( n <= 0 ) {return;}

	buffer[n] = '\n';

	printf("====REQUEST===\n");
	printf("%s\n", buffer);
	printf("===============\n");

	char method[16];
	char path[256];

	sscanf(
		buffer,
		"%15s %255s",
		method,
		path
	);

	printf(
		"[PID %d] %s %s\n",
		getpid(),
		method,
		path
	);

	if(strcmp(method, "GET") != 0){ send_405(client_fd); return; }

	if(strncmp(path, "/todo_app", 6) == 0){
		proxy_to_rails(client_fd, buffer);
		return;
	}
	
	if (strcmp(path, "/") == 0 ){
		strcpy(filename, "www/index.html");
	}else{
		snprintf(
			filename,
			sizeof(filename),
			"www%s",
			path
		);
	}
	send_file(
		client_fd,
		filename
	);
}
int connect_to_rails(void){
	int rails_fd;
	struct sockaddr_in addr;
	rails_fd = socket(
			AF_INET,
			SOCK_STREAM,
			0
		);
	if (rails_fd < 0){ return -1; }

	addr.sin_family = AF_INET;
	addr.sin_port = htons(3000);

	inet_pton(
		AF_INET,
		"127.0.0.1",
		&addr.sin_addr
	);
	if (connect(rails_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0){
		close(rails_fd);
		return -1;
	}
	return rails_fd;
}
void proxy_to_rails(int client_fd,  const char *request){
	int rails_fd;
	
	rails_fd = connect_to_rails();
	
	if(rails_fd < 0){
		send_response(
			client_fd,
			"502 Bad Gateway",
			get_content_type(filename),
			"<h1>Rails Not Running</h1>"
		);
		return;
	}

	write(rails_fd, request, strlen(request));
	
	char buffer[8192];

	int n;
	while (( n = read(rails_fd, buffer, sizeof(buffer))) > 0){
		write(client_fd, buffer, n);
	}

	close(rails_fd);
}

int main(void){
	signal(SIGCHLD, SIG_IGN);
	int server_fd;

	// 通信先住所を表す構造体
	struct sockaddr_in addr;
	
	char buffer[4096];


	server_fd=socket(AF_INET, SOCK_STREAM, 0);


	if (server_fd < 0){
		perror("socket");
		exit(EXIT_FAILURE);
	}

	int opt = 1;

	setsockopt(
		server_fd,
		SOL_SOCKET,
		SO_REUSEADDR,
		&opt,
		sizeof(opt)
	);

	addr.sin_family = AF_INET; 	// IPv6を使う

	/* CPUは整数をメモリに保存するときリトルエンディアンで保存する
	 * ネットワークではビックエンディアンが標準なのでhtonsで変換する
	 * htons:Host To Network Short  */
	addr.sin_port = htons(8080); 

	/* ソケットを8080番に割り当てる（待ち受けは始まっていない */
	addr.sin_addr.s_addr = INADDR_ANY;// 全部のIPアドレスで待ち受け

	if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) <0){
		perror("bind");
		close(server_fd);
		exit(EXIT_FAILURE);
	}

	/* server_idをサーバとして扱い、接続待ちキューのサイズを指定する */
	if (listen(server_fd, 10) < 0){
		perror("listen");
		close(server_fd);
		exit(EXIT_FAILURE);
	}

	printf("=================================\n");
	printf(" C Web Server Started\n");
	printf(" Port: %d\n", PORT);
	printf("=================================\n");

	while (1)
	{
		printf("fork");
		int client_fd = accept(
			server_fd,
			NULL,
			NULL
		);
		printf("server_fd=%d\n",server_fd);

		if (client_fd < 0){
			perror("accept");
			continue;
		}

		pid_t pid = fork();

		if ( pid < 0 ){
			perror("fork");
			close(client_fd);
			continue;
		}
		if ( pid == 0 ){
			close(server_fd);
			handle_client(client_fd);
			close(client_fd);
			exit(0);
		}
		close(client_fd);
	 }
	close(server_fd);

	return 0;
}
