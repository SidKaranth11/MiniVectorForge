# MiniVectorForge

CLI instructions:
1.Run this to create the exe file:-
g++ -std=c++17 main.cpp -o VectorSearch.exe
2.Run this after the exe file is created:-
.\VectorSearch.exe
3.Similarly for running the tests:-
g++ -std=c++17 tests.cpp -o tests.exe
.\tests.exe

Terminal will show:
"Available commands:
INSERT <id> <values>
DELETE <id>
SEARCH <k> <query values>
RECOVER
QUIT

Enter command:"

These are all the executable functions.
(query values is to search similar vectors to the vector made by the query values)
