#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include "Contact.hpp"

class PhoneBook
{
private:
	Contact	contacts[8];
	int		currentIndex;
	int		totalContacts;

	std::string	truncateString(const std::string &str) const;
	void		displayContact(int index) const;
	void		displayContactList() const;

public:
	PhoneBook();
	~PhoneBook();

	void	addContact();
	void	searchContact() const;
};

#endif
