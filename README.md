# C++ Module 00

42tokyo C++モジュール00の課題実装です。

## 概要

このモジュールでは、C++の基礎を学習します：
- 名前空間（namespaces）
- クラス（classes）
- メンバー関数（member functions）
- 標準入出力ストリーム（stdio streams）
- 初期化リスト（initialization lists）
- static、constキーワード
- その他の基本的な概念

## コンパイル要件

- コンパイラ: `c++`
- フラグ: `-Wall -Wextra -Werror -std=c++98`

## 課題

### Exercise 00: Megaphone

コマンドライン引数を大文字に変換して出力するプログラム。

```bash
cd ex00
make
./megaphone "shhhhh... I think the students are asleep..."
# 出力: SHHHHH... I THINK THE STUDENTS ARE ASLEEP...

./megaphone Damnit " ! " "Sorry students, I thought this thing was off."
# 出力: DAMNIT ! SORRY STUDENTS, I THOUGHT THIS THING WAS OFF.

./megaphone
# 出力: * LOUD AND UNBEARABLE FEEDBACK NOISE *
```

### Exercise 01: My Awesome PhoneBook

電話帳プログラムの実装。最大8件の連絡先を保存できます。

```bash
cd ex01
make
./phonebook
```

**コマンド:**
- `ADD`: 新しい連絡先を追加
- `SEARCH`: 連絡先を検索・表示
- `EXIT`: プログラムを終了

**連絡先の項目:**
- First Name（名前）
- Last Name（苗字）
- Nickname（ニックネーム）
- Phone Number（電話番号）
- Darkest Secret（最大の秘密）

**特徴:**
- 最大8件の連絡先を保存
- 9件目以降は古いものから上書き
- 検索時は10文字幅のカラム形式で表示
- 長いテキストは切り捨てて最後にドット表示

### Exercise 02: The Job Of Your Dreams (任意)

失われた`Account.cpp`ファイルを再現する課題。

```bash
cd ex02
# 42イントラネットから以下をダウンロード:
# - Account.hpp
# - tests.cpp
# - ログファイル
make
./account
```

**注意:** この課題はモジュール合格に必須ではありません。

## プロジェクト構造

```
cpp-00/
├── ex00/
│   ├── Makefile
│   └── megaphone.cpp
├── ex01/
│   ├── Makefile
│   ├── main.cpp
│   ├── Contact.hpp
│   ├── Contact.cpp
│   ├── PhoneBook.hpp
│   └── PhoneBook.cpp
├── ex02/
│   ├── Makefile
│   ├── Account.hpp (要ダウンロード)
│   ├── Account.cpp (実装が必要)
│   └── tests.cpp (要ダウンロード)
└── README.md
```

## クリーンアップ

各ディレクトリで以下のコマンドが使用できます：

```bash
make clean   # オブジェクトファイルを削除
make fclean  # すべての生成ファイルを削除
make re      # 再コンパイル
```

## 参考資料

- [C++ string reference](http://www.cplusplus.com/reference/string/string/)
- [C++ iomanip reference](http://www.cplusplus.com/reference/iomanip/)

## AIの使用について

この基礎学習フェーズでは、AIに過度に依存せず、自分で考えて実装することが推奨されています。ピアラーニング（仲間との学習）を活用しましょう。

## 出典

42 Network - C++ Module 00 課題資料 (Version: 11.0)
