# Address book
## Description
This branch implements a singly-linked list as a *library* to be used in an address book application.

It normally scans for a file named `addresses.csv` in the user's home directory. The file is to be formatted like such for every line:
`name,surname,email,phone`

If a line is malformed or empty, it will be skipped. If no `addresses.csv` file exists in the user's home directory, the program will initialize with an empty list.

The list is stored only in memory. It is not saved or exported upon program exit.

