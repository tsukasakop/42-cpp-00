#include <cstdlib>
#include <sstream>
#include <string>
#include <iostream>

// シンプルなテストフレームワーク
int g_test_count = 0;
int g_test_passed = 0;

#define TEST(suite, name) \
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

// megaphoneプログラムを実行して出力を取得するヘルパー関数
std::string runMegaphone(const std::string& args)
{
	std::string command = "../ex00/megaphone " + args + " 2>&1";
	FILE* pipe = popen(command.c_str(), "r");
	if (!pipe)
		return "ERROR";
	
	char buffer[128];
	std::string result = "";
	while (fgets(buffer, sizeof(buffer), pipe) != NULL)
	{
		result += buffer;
	}
	pclose(pipe);
	
	// 末尾の改行を削除
	if (!result.empty() && result[result.length() - 1] == '\n')
		result.erase(result.length() - 1);
	
	return result;
}

// テストケース1: 引数なしでエラーメッセージが表示されることを確認
// 参考: C++98標準に準拠したプログラム動作の検証
TEST(MegaphoneTest, NoArgumentsShowsNoise)
{
	std::string output = runMegaphone("");
	EXPECT_EQ(output, "* LOUD AND UNBEARABLE FEEDBACK NOISE *");
}

// テストケース2: 単一の引数が大文字に変換されることを確認
TEST(MegaphoneTest, SingleArgumentToUppercase)
{
	std::string output = runMegaphone("hello");
	EXPECT_EQ(output, "HELLO");
}

// テストケース3: 複数の引数が連結されて大文字に変換されることを確認
// 参考: 文字列操作とstd::toupper関数の動作検証
TEST(MegaphoneTest, MultipleArgumentsConcatenatedAndUppercase)
{
	std::string output = runMegaphone("\"hello world\"");
	EXPECT_EQ(output, "HELLO WORLD");
}

// テストケース4: 複数の分離した引数が連結されることを確認
TEST(MegaphoneTest, MultipleSeparateArgumentsConcatenated)
{
	std::string output = runMegaphone("hello world from 42");
	EXPECT_EQ(output, "HELLOWORLDFROM42");
}

// テストケース5: 小文字と大文字が混在する場合
TEST(MegaphoneTest, MixedCaseConverted)
{
	std::string output = runMegaphone("HeLLo WoRLd");
	EXPECT_EQ(output, "HELLOWORLD");
}

// テストケース6: 数字と特殊文字が含まれる場合
TEST(MegaphoneTest, NumbersAndSpecialCharacters)
{
	std::string output = runMegaphone("test123 !@#");
	EXPECT_EQ(output, "TEST123!@#");
}

// テストケース7: 空文字列を含む引数
TEST(MegaphoneTest, EmptyStringArgument)
{
	std::string output = runMegaphone("\"\"");
	EXPECT_EQ(output, "");
}

int main()
{
	std::cout << "\n=================================" << std::endl;
	std::cout << "Running Megaphone Tests" << std::endl;
	std::cout << "=================================" << std::endl;
	
	std::cout << "\n\n=================================" << std::endl;
	std::cout << "Tests: " << g_test_count << ", Assertions: " << g_test_passed << " passed" << std::endl;
	std::cout << "=================================" << std::endl;
	
	return 0;
}
