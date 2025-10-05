## 使用している環境

---

- **vscode**:       コードエディタです 
- **g++**:          コンパイラです
- **nlohmann_lib**: C++でJSONファイルを使用するために必要なライブラリです
- **http_lib**:     HTTP通信を使用するためのライブラリです
- **CMake**:        ビルドシステムを生成するツールです
- **Ninja**:        高速なビルドを実行するビルドシステムです
- **CUDA**:         NVIDIAが開発・提供しているGPU向けの汎用並列コンピューティングプラットフォーム及びプログラミングモデルです

---
  
## プロジェクトの構造
  

今回作成したコードはcodeディレクトリにすべて入っています.
code/srcにmainファイルとクラスごとに分けているcppファイルがあります.  
code/include/IncludeList.hppを見ていただければ,コード全体の構造がわかるようになっています.  
また各ディレクトリの役割は以下の通りです.
- **code/.vscode**: vscodeの設定をするディレクトリです
- **code/build**: ビルドファイルを保存するディレクトリです  
- **code/include**: 使用しているライブラリ(httplib.h,nlohmann)とコードのhppファイルを入れています
-  **code/problem**: post/getして入手した問題(json形式)を保存しておくディレクトリです
-  **code/prototype**: 以前作成したファイルを保存しているファイルです
-  **code/result**: アルゴリズムによって出力(json形式)されたファイルを保存しておくディレクトリデス
-  **code/src**: コードで使用するcppファイルを保存しておくディレクトリです
また,codeディレクトリの構造は以下の通りです.
```bash
code
├─.vscode
├─build
│  └─CMakeFiles
│      ├─4.0.2
│      │  ├─CompilerIdCUDA
│      │  │  └─tmp
│      │  └─CompilerIdCXX
│      ├─App.dir
│      │  └─src
│      │      └─function
│      ├─MyLib.dir
│      │  └─src
│      │      └─function
│      └─ShowIncludes
├─include
│  └─nlohmann
│      ├─detail
│      │  ├─conversions
│      │  ├─input
│      │  ├─iterators
│      │  ├─meta
│      │  │  └─call_std
│      │  └─output
│      └─thirdparty
│          └─hedley
├─problem
├─prototype
├─result
└─src
    └─function
```

  
---

## メモ
  ### ビルドファイルを作成する
  ##### 注:コンソールはx64 ``` Native Tools Command Prompt for VS 2022 ```を使用してください
  ```bash
  cmake -G Ninja -S . -B build
  ```  
  リリースビルドの場合(ビルドの最適化により処理速度が上がる)
  ```bash
  cmake -G Ninja -S . -B build -DCMAKE_BUILD_TYPE=Release
  ```
  ビルドを行う
  ```bash
  cmake --build build 
  ```

  ### 高専プロコン競技練習場
  ```URL
  https://procon2025.kasahara.dev/

  ```
  GET
  ```URL
  curl -X GET 'https://proconapi.kasahara.dev/procon2025/problems/1' -H 'Authorization: Bearer 0fdb8b14a61b7772639f35a1df4cc0342481f989858f083554cf742b12cc726d' --ssl-no-revoke
  ```

  ### make_match.exeの使い方

  1.簡易サーバーを起動する(詳しくは簡易サーバーマニュアルを参照して下さい)
  ```bash
  .\procon36_server_windows_amd64.exe -listen localhost:3000
  ``` 
  2.作成したい問題のサイズの指定<p>
  3.問題の時間設定を入力(秒)<p>
  4.開始までの時間の設定を入力<p>
  5.IPアドレスの入力<p>
  6.ポート番号の入力<p>
  7.『/match』と入力<p>
  8.入力に間違いがないならyes又はy,そうでないならno又はn<p>
  
---

<br><br><br>

# procon36 競技サーバー ユーザーマニュアル

## 起動方法

```bash
./procon36_server -listen :3000 -config match.json
```

### -listen

サーバーが接続を受け付けるアドレスを指定します。
接続されているどのネットワークからでも接続できるようにしたい場合は `:3000` のように設定してください。
実行しているマシン以外から接続できなくするには `127.0.0.1:3000` や `localhost:3000` のように設定してください。

### -config

試合の設定ファイルのパスを指定します。
指定しない場合は別途試合作成APIを利用して試合を作成する必要があります。
試合作成APIについては別途api_spec.htmlを参照してください。

## 試合の設定ファイル

試合の設定ファイルは下記の形式の JSON で記述します。
各フィールドの詳細については試合作成APIのドキュメントを参考にしてください
※試合作成APIのリクエストとはフィールド名など一部異なりますので注意してください。

設定ファイルの例
```json
{
  "match": {
    "players": [
      {"token": "player1", "name": "高専1"},
      {"token": "player2", "name": "高専2"}
    ],
    "problem": {
      "field": [
        [6, 3, 4, 0],
        [1, 5, 3, 5],
        [2, 7, 0, 6],
        [1, 2, 7, 4]
      ]
    },
    "duration": 300
  },
  "start": 10
}
```

