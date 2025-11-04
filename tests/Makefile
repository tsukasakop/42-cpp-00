# Makefile for CPP Module 00 Unit Tests
# 参考: Google Testを使用したC++プロジェクトのビルド設定

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -I..

# テストターゲット
TEST_MEGAPHONE = test_megaphone
TEST_CONTACT = test_contact
TEST_PHONEBOOK = test_phonebook

# ソースファイル
SRC_CONTACT = ../ex01/Contact.cpp
SRC_PHONEBOOK = ../ex01/PhoneBook.cpp

# オブジェクトファイル
OBJ_CONTACT = Contact.o
OBJ_PHONEBOOK = PhoneBook.o

# テスト実行可能ファイル
ALL_TESTS = $(TEST_MEGAPHONE) $(TEST_CONTACT) $(TEST_PHONEBOOK)

.PHONY: all clean fclean re test build_ex00

all: build_ex00 $(ALL_TESTS)

# ex00のmegaphoneをビルド
build_ex00:
	@echo "Building ex00/megaphone..."
	@$(MAKE) -C ../ex00

# test_megaphoneのビルド
$(TEST_MEGAPHONE): test_megaphone.cpp build_ex00
	@echo "Building $(TEST_MEGAPHONE)..."
	$(CXX) $(CXXFLAGS) test_megaphone.cpp -o $(TEST_MEGAPHONE)

# Contactクラスのオブジェクトファイル
$(OBJ_CONTACT): $(SRC_CONTACT)
	@echo "Compiling Contact.cpp..."
	$(CXX) $(CXXFLAGS) -c $(SRC_CONTACT) -o $(OBJ_CONTACT)

# test_contactのビルド
$(TEST_CONTACT): test_contact.cpp $(OBJ_CONTACT)
	@echo "Building $(TEST_CONTACT)..."
	$(CXX) $(CXXFLAGS) test_contact.cpp $(OBJ_CONTACT) -o $(TEST_CONTACT)

# PhoneBookクラスのオブジェクトファイル
$(OBJ_PHONEBOOK): $(SRC_PHONEBOOK)
	@echo "Compiling PhoneBook.cpp..."
	$(CXX) $(CXXFLAGS) -c $(SRC_PHONEBOOK) -o $(OBJ_PHONEBOOK)

# test_phonebookのビルド
$(TEST_PHONEBOOK): test_phonebook.cpp $(OBJ_CONTACT) $(OBJ_PHONEBOOK)
	@echo "Building $(TEST_PHONEBOOK)..."
	$(CXX) $(CXXFLAGS) test_phonebook.cpp $(OBJ_CONTACT) $(OBJ_PHONEBOOK) -o $(TEST_PHONEBOOK)

# すべてのテストを実行
test: all
	@echo "\n=== Running Megaphone Tests ==="
	./$(TEST_MEGAPHONE)
	@echo "\n=== Running Contact Tests ==="
	./$(TEST_CONTACT)
	@echo "\n=== Running PhoneBook Tests ==="
	./$(TEST_PHONEBOOK)
	@echo "\n=== All Tests Completed ==="

# 個別のテスト実行
test_megaphone_only: $(TEST_MEGAPHONE)
	@echo "Running megaphone tests..."
	./$(TEST_MEGAPHONE)

test_contact_only: $(TEST_CONTACT)
	@echo "Running contact tests..."
	./$(TEST_CONTACT)

test_phonebook_only: $(TEST_PHONEBOOK)
	@echo "Running phonebook tests..."
	./$(TEST_PHONEBOOK)

# クリーンアップ
clean:
	rm -f $(OBJ_CONTACT) $(OBJ_PHONEBOOK)
	@$(MAKE) -C ../ex00 clean

fclean: clean
	rm -f $(ALL_TESTS)
	@$(MAKE) -C ../ex00 fclean

re: fclean all

.PHONY: all clean fclean re test test_megaphone_only test_contact_only test_phonebook_only build_ex00
