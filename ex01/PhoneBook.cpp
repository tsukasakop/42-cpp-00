#include "PhoneBook.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

PhoneBook::PhoneBook() : currentIndex(0), totalContacts(0)
{
}

PhoneBook::~PhoneBook()
{
}

std::string PhoneBook::truncateString(const std::string &str) const
{
	if (str.length() > 10)
		return (str.substr(0, 9) + ".");
	return (str);
}

void PhoneBook::displayContact(int index) const
{
	std::cout << "First Name: " << contacts[index].getFirstName() << std::endl;
	std::cout << "Last Name: " << contacts[index].getLastName() << std::endl;
	std::cout << "Nickname: " << contacts[index].getNickname() << std::endl;
	std::cout << "Phone Number: " << contacts[index].getPhoneNumber() << std::endl;
	std::cout << "Darkest Secret: " << contacts[index].getDarkestSecret() << std::endl;
}

void PhoneBook::displayContactList() const
{
	std::cout << std::setw(10) << std::right << "Index" << "|";
	std::cout << std::setw(10) << std::right << "First Name" << "|";
	std::cout << std::setw(10) << std::right << "Last Name" << "|";
	std::cout << std::setw(10) << std::right << "Nickname" << std::endl;

	for (int i = 0; i < totalContacts; i++)
	{
		std::cout << std::setw(10) << std::right << i << "|";
		std::cout << std::setw(10) << std::right << truncateString(contacts[i].getFirstName()) << "|";
		std::cout << std::setw(10) << std::right << truncateString(contacts[i].getLastName()) << "|";
		std::cout << std::setw(10) << std::right << truncateString(contacts[i].getNickname()) << std::endl;
	}
}

void PhoneBook::addContact()
{
	std::string input;
	Contact newContact;

	std::cout << "Enter first name: ";
	std::getline(std::cin, input);
	if (std::cin.eof() || input.empty())
	{
		std::cout << "Error: First name cannot be empty" << std::endl;
		return;
	}
	newContact.setFirstName(input);

	std::cout << "Enter last name: ";
	std::getline(std::cin, input);
	if (std::cin.eof() || input.empty())
	{
		std::cout << "Error: Last name cannot be empty" << std::endl;
		return;
	}
	newContact.setLastName(input);

	std::cout << "Enter nickname: ";
	std::getline(std::cin, input);
	if (std::cin.eof() || input.empty())
	{
		std::cout << "Error: Nickname cannot be empty" << std::endl;
		return;
	}
	newContact.setNickname(input);

	std::cout << "Enter phone number: ";
	std::getline(std::cin, input);
	if (std::cin.eof() || input.empty())
	{
		std::cout << "Error: Phone number cannot be empty" << std::endl;
		return;
	}
	newContact.setPhoneNumber(input);

	std::cout << "Enter darkest secret: ";
	std::getline(std::cin, input);
	if (std::cin.eof() || input.empty())
	{
		std::cout << "Error: Darkest secret cannot be empty" << std::endl;
		return;
	}
	newContact.setDarkestSecret(input);

	contacts[currentIndex] = newContact;
	currentIndex = (currentIndex + 1) % 8;
	if (totalContacts < 8)
		totalContacts++;

	std::cout << "Contact added successfully!" << std::endl;
}

void PhoneBook::searchContact() const
{
	if (totalContacts == 0)
	{
		std::cout << "PhoneBook is empty!" << std::endl;
		return;
	}

	displayContactList();

	std::cout << "Enter index to display: ";
	std::string input;
	std::getline(std::cin, input);
	
	if (std::cin.eof())
		return;

	std::stringstream ss(input);
	int index;
	
	if (!(ss >> index) || !(ss.eof()))
	{
		std::cout << "Error: Invalid index" << std::endl;
		return;
	}

	if (index < 0 || index >= totalContacts)
	{
		std::cout << "Error: Index out of range" << std::endl;
		return;
	}

	displayContact(index);
}
