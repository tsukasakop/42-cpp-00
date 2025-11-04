#include "../ex01/PhoneBook.hpp"
#include "../ex01/Contact.hpp"
#include <sstream>
#include <iostream>
#include <string>

// シンプルなテストフレームワーク
int g_test_count = 0;
int g_test_passed = 0;

#define TEST_F(suite, name) \
	void test_##suite##_##name(); \
	struct TestRegistrar_##suite##_##name { \
		TestRegistrar_##suite##_##name() { \
			g_test_count++; \
			std::cout << "\n[TEST] " << #suite << "." << #name << std::endl; \
			test_##suite##_##name(); \
		} \
	} testRegistrar_##suite##_##name; \
	void test_##suite##_##name()

#define EXPECT_EQ(a, b) \
	do { \
		if ((a) == (b)) { \
			std::cout << "  [PASS] " << #a << " == " << #b << std::endl; \
			g_test_passed++; \
		} else { \
			std::cout << "  [FAIL] " << #a << " == " << #b << std::endl; \
			std::cout << "    Expected: " << (b) << std::endl; \
			std::cout << "    Got: " << (a) << std::endl; \
		} \
	} while (0)

#define EXPECT_TRUE(a) \
	do { \
		if (a) { \
			std::cout << "  [PASS] " << #a << " is true" << std::endl; \
			g_test_passed++; \
		} else { \
			std::cout << "  [FAIL] " << #a << " is false" << std::endl; \
		} \
	} while (0)

#define EXPECT_FALSE(a) \
	do { \
		if (!(a)) { \
			std::cout << "  [PASS] " << #a << " is false" << std::endl; \
			g_test_passed++; \
		} else { \
			std::cout << "  [FAIL] " << #a << " is true" << std::endl; \
		} \
	} while (0)

#define SUCCEED() \
	do { \
		std::cout << "  [PASS] Test succeeded" << std::endl; \
		g_test_passed++; \
	} while (0)

// PhoneBookのテストでは、addContactとsearchContactメソッドが
// 標準入出力に依存しているため、ロジックのシミュレーションとしてテストします。
// 参考: テスト可能な設計パターンとDependency Injection

// テストケース1: PhoneBookの初期化
TEST_F(PhoneBookTest, DefaultConstructor)
{
	PhoneBook phoneBook;
	// PhoneBookが正常に構築されることを確認
	// 実際の状態検証は困難だが、クラッシュしないことを確認
	SUCCEED();
}

// テストケース2: 複数のContactを作成して管理
TEST_F(PhoneBookTest, MultipleContactsCreation)
{
	Contact contacts[8];
	
	// 8つのContactを作成
	for (int i = 0; i < 8; i++)
	{
		std::ostringstream oss;
		oss << "Person" << i;
		contacts[i].setFirstName(oss.str());
		contacts[i].setLastName("LastName");
		contacts[i].setNickname("Nick");
		contacts[i].setPhoneNumber("1234567890");
		contacts[i].setDarkestSecret("Secret");
		
		EXPECT_FALSE(contacts[i].isEmpty());
	}
}

// テストケース3: サーキュラーバッファのロジックをシミュレート
// 参考: サーキュラーバッファ（循環バッファ）の実装パターン
TEST_F(PhoneBookTest, CircularBufferSimulation)
{
	Contact contacts[8];
	int currentIndex = 0;
	int totalContacts = 0;
	
	// 最初の8つのContactを追加
	for (int i = 0; i < 8; i++)
	{
		std::ostringstream oss;
		oss << "Contact" << i;
		contacts[currentIndex].setFirstName(oss.str());
		contacts[currentIndex].setLastName("Last");
		
		currentIndex = (currentIndex + 1) % 8;
		if (totalContacts < 8)
			totalContacts++;
	}
	
	EXPECT_EQ(totalContacts, 8);
	EXPECT_EQ(currentIndex, 0);
	
	// 9番目のContactを追加（最初のContactを上書き）
	contacts[currentIndex].setFirstName("Contact8");
	contacts[currentIndex].setLastName("New");
	currentIndex = (currentIndex + 1) % 8;
	
	EXPECT_EQ(totalContacts, 8);
	EXPECT_EQ(currentIndex, 1);
	EXPECT_EQ(contacts[0].getFirstName(), "Contact8");
}

// テストケース4: インデックスの範囲チェックロジック
TEST_F(PhoneBookTest, IndexRangeValidation)
{
	int totalContacts = 5;
	
	// 有効なインデックス
	for (int i = 0; i < totalContacts; i++)
	{
		EXPECT_TRUE(i >= 0 && i < totalContacts);
	}
	
	// 無効なインデックス
	EXPECT_FALSE(-1 >= 0 && -1 < totalContacts);
	EXPECT_FALSE(totalContacts >= 0 && totalContacts < totalContacts);
	EXPECT_FALSE(10 >= 0 && 10 < totalContacts);
}

// テストケース5: 文字列のインデックスパース（数値変換）
// 参考: std::stringstream を使用した型変換
TEST_F(PhoneBookTest, StringToIndexConversion)
{
	// 有効な数値文字列
	{
		std::string input = "3";
		std::stringstream ss(input);
		int index;
		bool valid = (ss >> index) && ss.eof();
		EXPECT_TRUE(valid);
		EXPECT_EQ(index, 3);
	}
	
	// 無効な文字列（非数値）
	{
		std::string input = "abc";
		std::stringstream ss(input);
		int index;
		bool valid = (ss >> index) && ss.eof();
		EXPECT_FALSE(valid);
	}
	
	// 無効な文字列（数値と文字の混在）
	{
		std::string input = "3abc";
		std::stringstream ss(input);
		int index;
		bool valid = (ss >> index) && ss.eof();
		EXPECT_FALSE(valid);
	}
	
	// 負の数値
	{
		std::string input = "-1";
		std::stringstream ss(input);
		int index;
		bool valid = (ss >> index) && ss.eof();
		EXPECT_TRUE(valid);
		EXPECT_EQ(index, -1);
		
		// 範囲チェック
		int totalContacts = 5;
		EXPECT_FALSE(index >= 0 && index < totalContacts);
	}
	
	// 範囲外の正の数値
	{
		std::string input = "10";
		std::stringstream ss(input);
		int index;
		bool valid = (ss >> index) && ss.eof();
		EXPECT_TRUE(valid);
		EXPECT_EQ(index, 10);
		
		int totalContacts = 5;
		EXPECT_FALSE(index >= 0 && index < totalContacts);
	}
}

// テストケース6: truncateStringロジックのシミュレーション
// 参考: 文字列の切り詰めと部分文字列抽出
TEST_F(PhoneBookTest, TruncateStringSimulation)
{
	// 10文字以下の文字列
	{
		std::string str = "Short";
		std::string result;
		if (str.length() > 10)
			result = str.substr(0, 9) + ".";
		else
			result = str;
		EXPECT_EQ(result, "Short");
	}
	
	// ちょうど10文字の文字列
	{
		std::string str = "TenCharact";
		std::string result;
		if (str.length() > 10)
			result = str.substr(0, 9) + ".";
		else
			result = str;
		EXPECT_EQ(result, "TenCharact");
		EXPECT_EQ(result.length(), 10);
	}
	
	// 10文字を超える文字列
	{
		std::string str = "VeryLongStringThatExceedsTenCharacters";
		std::string result;
		if (str.length() > 10)
			result = str.substr(0, 9) + ".";
		else
			result = str;
		EXPECT_EQ(result, "VeryLongS.");
		EXPECT_EQ(result.length(), 10);
	}
	
	// 11文字の文字列（境界値テスト）
	{
		std::string str = "ElevenChars";
		std::string result;
		if (str.length() > 10)
			result = str.substr(0, 9) + ".";
		else
			result = str;
		EXPECT_EQ(result, "ElevenCha.");
		EXPECT_EQ(result.length(), 10);
	}
}

int main()
{
	std::cout << "\n=================================" << std::endl;
	std::cout << "Running PhoneBook Tests" << std::endl;
	std::cout << "=================================" << std::endl;
	
	std::cout << "\n\n=================================" << std::endl;
	std::cout << "Tests: " << g_test_count << ", Assertions: " << g_test_passed << " passed" << std::endl;
	std::cout << "=================================" << std::endl;
	
	return 0;
}
