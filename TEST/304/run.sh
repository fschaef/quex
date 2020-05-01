echo "-- Running Quex"
quex -i mini.qx
echo "-- View Result"
ls -d ./Lexer
echo "-- Compile with C++17 rules"
g++ -c Lexer/Lexer.cpp -std=c++17 -o Lexer.o -I.
echo "-- View Result"
ls Lexer.o
echo "-- Cleaning"
rm -rf Lexer*
