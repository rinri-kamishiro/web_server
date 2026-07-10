# C言語製HTTPサーバ
## 目的
- HTTPの仕組みを理解する
- ソケット通信を学ぶ
- Linuxサーバプログラミングを学ぶ
- Railsアプリの前段階として動かせるようにする

## 必須要件
### ネットワーク
- TCPソケットを利用
- ポート8080で待ち受け
- localhostから接続可能

## 実装したい機能
- [x] TCPソケット
- [x] HTTP GET
- [x] HTML返却
- [ ] 複数ファイル配信

### STEP1
TCP接続を受け付ける

ソケットを作るようにOSに指示する
`server_fd = socket(AF_INET, SOCK_STREAM, 0);`
socketの戻り値がカーネル内で通信口となる

### STEP2
ブラウザからのリクエストを表示する

### STEP3
Helloを返す

### STEP4
HTMLを返す

### STEP5
ファイルを返す

### STEP6
複数アクセス対応

### STEP7
Railsへ転送

# 非機能要件
## 開発環境
- Ubuntu
- gcc
- make

## コード品質
- C99準拠
- メモリリークなし
- valgrindで確認

## 今後できたらいいな
- HTTPS
- HTTP/2
- HTTP/3
- CGI
- WebSocket
- 認証

# 理論
ブラウザで「http://localhost:8080」にアクセスすると
GET / HTTP/1.1
Host: localhost:8080　という文字列が送られてくる。
→Webサーバの本質は「ソケットから文字列を受け取って、それに応じた文字列を返す」だけ

ソケットとは：ネットワーク通信のためのファイルのようなもの
Railsへのリバースプロキシを書くときはブラウザとのソケット・Railsとのソケットの2を扱うことになる

acceptは接続が来るまで停止し待つ→接続が来るとclient_fdが新しいソケットを返す

# メモ
sockaddr_inは通信先住所を表現する構造体。
server_fd：通信先住所を格納
listen：引数のソケットをサーバとして使う。受付用ソケット
accept：通信用ソケット