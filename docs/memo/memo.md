# 技術力を付けたい

## やりたいこと
- 応用情報技術者とる
- 自作webサーバを立てる（Ｃ）
- 自作C言語製Webサーバー×Railsアプリ
- toodapp

## 方針
1. 自作Webサーバ（C）
	- HTTP GET対応
	- 静的ファイル配信
	- 404対応
	- マルチスレッド対応
	- Railsへのリバースプロキシ
	
2. 自作C言語製Webサーバ×Railsアプリ
	- リバースプロキシ方式（自作Webサーバ→Rails（Puma）
  
## 構想を練ろう

Cサーバ（index.html返却）
↓
静的ファイル配信
↓
Railsへプロキシ
↓
Rails App 作成