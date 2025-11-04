#include "../ex01/Contact.hpp"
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

// テストケース1: デフォルトコンストラクタでContactが空であることを確認
// 参考: オブジェクトの初期化状態の検証
TEST_F(ContactTest, DefaultConstructorCreatesEmptyContact)
{
	Contact contact;
	EXPECT_TRUE(contact.isEmpty());
	EXPECT_EQ(contact.getFirstName(), "");
	EXPECT_EQ(contact.getLastName(), "");
	EXPECT_EQ(contact.getNickname(), "");
	EXPECT_EQ(contact.getPhoneNumber(), "");
	EXPECT_EQ(contact.getDarkestSecret(), "");
}

// テストケース2: setFirstNameとgetFirstNameが正しく動作することを確認
TEST_F(ContactTest, SetAndGetFirstName)
{
	Contact contact;
	std::string firstName = "John";
	contact.setFirstName(firstName);
	EXPECT_EQ(contact.getFirstName(), firstName);
	EXPECT_FALSE(contact.isEmpty());
}

// テストケース3: setLastNameとgetLastNameが正しく動作することを確認
TEST_F(ContactTest, SetAndGetLastName)
{
	Contact contact;
	std::string lastName = "Doe";
	contact.setLastName(lastName);
	EXPECT_EQ(contact.getLastName(), lastName);
}

// テストケース4: setNicknameとgetNicknameが正しく動作することを確認
TEST_F(ContactTest, SetAndGetNickname)
{
	Contact contact;
	std::string nickname = "JD";
	contact.setNickname(nickname);
	EXPECT_EQ(contact.getNickname(), nickname);
}

// テストケース5: setPhoneNumberとgetPhoneNumberが正しく動作することを確認
TEST_F(ContactTest, SetAndGetPhoneNumber)
{
	Contact contact;
	std::string phoneNumber = "************";
	contact.setPhoneNumber(phoneNumber);
	EXPECT_EQ(contact.getPhoneNumber(), phoneNumber);
}

// テストケース6: setDarkestSecretとgetDarkestSecretが正しく動作することを確認
TEST_F(ContactTest, SetAndGetDarkestSecret)
{
	Contact contact;
	std::string secret = "Afraid of spiders";
	contact.setDarkestSecret(secret);
	EXPECT_EQ(contact.getDarkestSecret(), secret);
}

// テストケース7: isEmpty()メソッドの動作確認 - FirstNameが空の場合
// 参考: std::string::empty()メソッドの動作仕様
TEST_F(ContactTest, IsEmptyReturnsTrueWhenFirstNameIsEmpty)
{
	Contact contact;
	contact.setLastName("Doe");
	contact.setNickname("JD");
	contact.setPhoneNumber("123-456-7890");
	contact.setDarkestSecret("Secret");
	
	// FirstNameが空なので、isEmpty()はtrueを返すべき
	EXPECT_TRUE(contact.isEmpty());
}

// テストケース8: isEmpty()メソッドの動作確認 - FirstNameが設定されている場合
TEST_F(ContactTest, IsEmptyReturnsFalseWhenFirstNameIsSet)
{
	Contact contact;
	contact.setFirstName("John");
	EXPECT_FALSE(contact.isEmpty());
}

// テストケース9: 全フィールドを設定した完全なContactの検証
TEST_F(ContactTest, FullContactInformation)
{
	Contact contact;
	contact.setFirstName("John");
	contact.setLastName("Doe");
	contact.setNickname("JD");
	contact.setPhoneNumber("123-456-7890");
	contact.setDarkestSecret("Loves cats");
	
	EXPECT_FALSE(contact.isEmpty());
	EXPECT_EQ(contact.getFirstName(), "John");
	EXPECT_EQ(contact.getLastName(), "Doe");
	EXPECT_EQ(contact.getNickname(), "JD");
	EXPECT_EQ(contact.getPhoneNumber(), "123-456-7890");
	EXPECT_EQ(contact.getDarkestSecret(), "Loves cats");
}

// テストケース10: 長い文字列の設定と取得
TEST_F(ContactTest, LongStringsHandling)
{
	Contact contact;
	std::string longName = "VeryLongFirstNameThatExceedsTenCharacters";
	contact.setFirstName(longName);
	EXPECT_EQ(contact.getFirstName(), longName);
	EXPECT_FALSE(contact.isEmpty());
}

// テストケース11: 空文字列の設定（FirstName以外）
TEST_F(ContactTest, EmptyStringForNonFirstNameFields)
{
	Contact contact;
	contact.setFirstName("John");
	contact.setLastName("");
	contact.setNickname("");
	contact.setPhoneNumber("");
	contact.setDarkestSecret("");
	
	EXPECT_FALSE(contact.isEmpty());
	EXPECT_EQ(contact.getLastName(), "");
	EXPECT_EQ(contact.getNickname(), "");
}

// テストケース12: 特殊文字を含む文字列の処理
// 参考: std::stringの多様な文字セット対応
TEST_F(ContactTest, SpecialCharactersInFields)
{
	Contact contact;
	contact.setFirstName("John-Paul");
	contact.setPhoneNumber("+1 (555) 123-4567");
	contact.setDarkestSecret("I love C++ & 42!");
	
	EXPECT_EQ(contact.getFirstName(), "John-Paul");
	EXPECT_EQ(contact.getPhoneNumber(), "+1 (555) 123-4567");
	EXPECT_EQ(contact.getDarkestSecret(), "I love C++ & 42!");
}

// テストケース13: フィールドの上書き
TEST_F(ContactTest, OverwritingFields)
{
	Contact contact;
	contact.setFirstName("John");
	contact.setFirstName("Jane");
	EXPECT_EQ(contact.getFirstName(), "Jane");
	
	contact.setPhoneNumber("111-111-1111");
	contact.setPhoneNumber("222-222-2222");
	EXPECT_EQ(contact.getPhoneNumber(), "222-222-2222");
}

int main()
{
	std::cout << "\n=================================" << std::endl;
	std::cout << "Running Contact Tests" << std::endl;
	std::cout << "=================================" << std::endl;
	
	std::cout << "\n\n=================================" << std::endl;
	std::cout << "Tests: " << g_test_count << ", Assertions: " << g_test_passed << " passed" << std::endl;
	std::cout << "=================================" << std::endl;
	
	return 0;
}
