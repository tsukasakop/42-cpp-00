# CPP Module 00 ユニットテスト

このディレクトリには、CPP Module 00 の ex00 と ex01 のユニットテストが含まれています。

**参考文献**:
- [Google Test Documentation](https://google.github.io/googletest/)
- [C++98 Standard](https://cplusplus.com/)

## テストの概要

### 1. test_megaphone.cpp
ex00 の megaphone プログラムのテスト:
- 引数なしでのエラーメッセージ表示
- 単一引数の大文字変換
- 複数引数の連結と大文字変換
- 特殊文字や数字の処理

### 2. test_contact.cpp
Contact クラスのユニットテスト:
- デフォルトコンストラクタ
- setter/getter メソッドの動作確認
- isEmpty() メソッドのロジック検証
- 長い文字列や特殊文字の処理

### 3. test_phonebook.cpp
PhoneBook クラスのユニットテスト:
- サーキュラーバッファのロジック検証
- インデックス範囲チェック
- 文字列から数値への変換ロジック
- 文字列切り詰め（truncate）ロジック

## セットアップ

### 前提条件

このテストスイートは**外部ライブラリ不要**です。C++98標準ライブラリのみを使用しています。

- C++コンパイラ (c++, g++, clang++ など)
- Makeビルドシステム

注記: 以前はGoogle Testを使用していましたが、C++98互換性のためにカスタムの軽量テストフレームワークに移行しました。

## ビルドとテストの実行

### すべてのテストをビルド

```bash
cd tests
make
```

### すべてのテストを実行

```bash
make test
```

### 個別のテスト実行

```bash
# megaphone のテストのみ
make test_megaphone_only

# Contact クラスのテストのみ
make test_contact_only

# PhoneBook クラスのテストのみ
make test_phonebook_only
```

### クリーンアップ

```bash
# オブジェクトファイルを削除
make clean

# すべてのビルド成果物を削除
make fclean

# 再ビルド
make re
```

## テストケースの詳細

### test_megaphone.cpp

1. **NoArgumentsShowsNoise**: 引数なしで実行したときに正しいエラーメッセージが表示されることを確認
2. **SingleArgumentToUppercase**: 単一引数が大文字に変換されることを確認
3. **MultipleArgumentsConcatenatedAndUppercase**: 複数引数が連結され、大文字に変換されることを確認
4. **MultipleSeparateArgumentsConcatenated**: 分離した複数引数が正しく連結されることを確認
5. **MixedCaseConverted**: 大文字小文字混在の入力が正しく変換されることを確認
6. **NumbersAndSpecialCharacters**: 数字と特殊文字が正しく処理されることを確認
7. **EmptyStringArgument**: 空文字列引数の処理を確認

### test_contact.cpp

1. **DefaultConstructorCreatesEmptyContact**: デフォルトコンストラクタで空の Contact が作成されることを確認
2. **SetAndGetFirstName**: FirstName の setter/getter が正しく動作することを確認
3. **SetAndGetLastName**: LastName の setter/getter が正しく動作することを確認
4. **SetAndGetNickname**: Nickname の setter/getter が正しく動作することを確認
5. **SetAndGetPhoneNumber**: PhoneNumber の setter/getter が正しく動作することを確認
6. **SetAndGetDarkestSecret**: DarkestSecret の setter/getter が正しく動作することを確認
7. **IsEmptyReturnsTrueWhenFirstNameIsEmpty**: FirstName が空のとき isEmpty() が true を返すことを確認
8. **IsEmptyReturnsFalseWhenFirstNameIsSet**: FirstName が設定されているとき isEmpty() が false を返すことを確認
9. **FullContactInformation**: すべてのフィールドを設定した完全な Contact の動作確認
10. **LongStringsHandling**: 長い文字列の処理を確認
11. **EmptyStringForNonFirstNameFields**: FirstName 以外のフィールドに空文字列を設定した場合の動作確認
12. **SpecialCharactersInFields**: 特殊文字を含む文字列の処理を確認
13. **OverwritingFields**: フィールドの上書きが正しく動作することを確認

### test_phonebook.cpp

1. **DefaultConstructor**: PhoneBook のデフォルトコンストラクタが正常に動作することを確認
2. **MultipleContactsCreation**: 複数の Contact を作成できることを確認
3. **CircularBufferSimulation**: サーキュラーバッファロジック（8件を超えたときの上書き）を検証
4. **IndexRangeValidation**: インデックス範囲チェックロジックの検証
5. **StringToIndexConversion**: 文字列から数値インデックスへの変換ロジックを検証（有効/無効な入力）
6. **TruncateStringSimulation**: 10文字を超える文字列の切り詰めロジックを検証

## トラブルシューティング

### コンパイルエラー

エラーメッセージ: `error: ...`

**解決方法**:
1. C++コンパイラがインストールされているか確認: `c++ --version`
2. ex00とex01のソースファイルが正しくビルドされるか確認
3. `make fclean && make` でクリーンビルドを試す

### テスト失敗

テストが失敗する場合:
1. 失敗したテストの出力を確認
2. 期待値と実際の値を比較
3. 元のプログラムにバグがないか確認

### C++98 標準準拠

このプロジェクトは C++98 標準に厳密に準拠しています。

**注意点**:
- 初期化リストや range-based for ループなどの C++11 機能は使用できません
- NULL の代わりに 0 を使用
- auto キーワードは使用できません

## CI/CD 統合

このテストスイートは、外部依存なしで継続的インテグレーション（CI）パイプラインに統合できます。

### GitHub Actions の例

```yaml
name: CPP Module 00 Tests

on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - name: Build and Run Tests
        run: |
          cd tests
          make test
```

## 貢献

テストケースの追加や改善の提案は歓迎します。以下のガイドラインに従ってください:

1. C++98 標準に準拠すること
2. 各テストケースに明確なコメントを付けること
3. テストの根拠となる文献や仕様を記載すること
4. エッジケースと境界値のテストを含めること

## ライセンス

このテストスイートは、42 Tokyo の CPP Module 00 プロジェクトの一部です。

## 参考資料

- [Google Test Primer](https://google.github.io/googletest/primer.html)
- [Google Test FAQ](https://google.github.io/googletest/faq.html)
- [C++98 Reference](https://cplusplus.com/reference/)
- [42 Tokyo Curriculum](https://42tokyo.jp/)
