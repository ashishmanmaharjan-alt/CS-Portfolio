# CS Portfolio - Corner Grocer Item-Tracking Program

## 1. Project Summary and Problem Solved
For this project, I built the Corner Grocer Item-Tracking Program in C++. The program reads a text file of grocery items bought during the day and counts how many times each item shows up. It also creates a backup file called `frequency.dat`. The user gets a menu where they can search for one item, see all the item counts, view a histogram made of asterisks, or exit. The whole point of the program is to help a grocery store see which items are bought the most so they can make better decisions about stock.

## 2. What I Did Particularly Well
I think my strongest part was keeping the code organized. I put the tracking logic into a `GroceryTracker` class instead of cramming everything into `main`, and I made sure the menu and item search didn’t crash if the user typed something unexpected. I also spent extra time making the histogram output line up neatly so it was easy to read.

## 3. Where Could I Enhance My Code?
If I had more time, I would improve a few things:
- I could switch from `std::map` to `unordered_map` if I didn’t need the items sorted, which would make lookups faster on large files.
- I could add better error handling for when the input file is missing or can’t be opened.
- I could trim whitespace and make the item search case-insensitive so users don’t have to type the exact capitalization.
- I could split the class into a `.h` and `.cpp` file instead of keeping everything in `main.cpp`.

## 4. Most Challenging Parts and How I Overcame Them
The hardest part for me was dealing with file input and making sure the program didn’t mess up `frequency.dat` if it ran more than once. I kept getting issues with the file stream state. I worked through it by reading the C++ file stream docs, testing different edge cases, and stepping through the code to see where it failed. I also added checks to make sure the file opened correctly before trying to read or write.

## 5. Transferable Skills
This project gave me practice with skills I’ll definitely use again:
- Reading and writing files with `ifstream` and `ofstream`
- Using `std::map` to count and sort data
- Writing classes and member functions
- Building a menu-driven console program
- Basic input validation and error handling
- Writing comments and keeping code readable

## 6. How I Made the Program Maintainable, Readable, and Adaptable
I tried to make the program easy to come back to later. I used clear function and variable names, kept each function doing one job, and added comments where the logic wasn’t obvious. The `GroceryTracker` class is also easy to extend—if I needed to add another menu option or read a different file, I could do it without rewriting everything.
